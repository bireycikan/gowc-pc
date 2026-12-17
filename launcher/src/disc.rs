use std::collections::HashMap;
use std::fmt;
use std::fs::File;
use std::io::{self, BufReader, Read, Seek, SeekFrom};
use std::path::Path;

use crate::trophies;

pub const TITLE_ID: &str = "BCUS98229";

const SECTOR: u64 = 2048;
const MAX_READ: u32 = 16 * 1024 * 1024;

#[derive(Debug, Clone, Copy)]
struct Entry {
    extent: u32,
    size: u32,
    directory: bool,
}

fn invalid(message: &str) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, message.to_string())
}

fn le32(bytes: &[u8], at: usize) -> u32 {
    u32::from_le_bytes([bytes[at], bytes[at + 1], bytes[at + 2], bytes[at + 3]])
}

fn le16(bytes: &[u8], at: usize) -> u16 {
    u16::from_le_bytes([bytes[at], bytes[at + 1]])
}

fn plain_name(record: &[u8]) -> String {
    if record == [0] || record == [1] {
        return String::new();
    }
    let name = String::from_utf8_lossy(record);
    let name = name.split(';').next().unwrap_or_default();
    name.strip_suffix('.').unwrap_or(name).to_string()
}

pub struct Image<R: Read + Seek> {
    reader: R,
    root: Entry,
}

impl<R: Read + Seek> Image<R> {
    pub fn new(mut reader: R) -> io::Result<Image<R>> {
        let mut descriptor = [0u8; SECTOR as usize];
        reader.seek(SeekFrom::Start(16 * SECTOR))?;
        reader.read_exact(&mut descriptor)?;
        if descriptor[0] != 1 || &descriptor[1..6] != b"CD001" {
            return Err(invalid("not an ISO 9660 disc image"));
        }
        let root = Entry { extent: le32(&descriptor, 156 + 2), size: le32(&descriptor, 156 + 10), directory: true };
        Ok(Image { reader, root })
    }

    fn read_extent(&mut self, entry: Entry) -> io::Result<Vec<u8>> {
        if entry.size > MAX_READ {
            return Err(invalid("a file on the disc image is too large to read"));
        }
        let mut bytes = vec![0u8; entry.size as usize];
        self.reader.seek(SeekFrom::Start(u64::from(entry.extent) * SECTOR))?;
        self.reader.read_exact(&mut bytes)?;
        Ok(bytes)
    }

    fn records(&mut self, directory: Entry) -> io::Result<Vec<(String, Entry)>> {
        let bytes = self.read_extent(directory)?;
        let mut found = Vec::new();
        let mut at = 0usize;
        while at < bytes.len() {
            let length = bytes[at] as usize;
            if length == 0 {
                at = (at / SECTOR as usize + 1) * SECTOR as usize;
                continue;
            }
            if length < 34 || at + length > bytes.len() {
                return Err(invalid("a broken directory on the disc image"));
            }
            let record = &bytes[at..at + length];
            let name_length = record[32] as usize;
            if 33 + name_length > length {
                return Err(invalid("a broken directory on the disc image"));
            }
            let entry = Entry { extent: le32(record, 2), size: le32(record, 10), directory: record[25] & 2 != 0 };
            found.push((plain_name(&record[33..33 + name_length]), entry));
            at += length;
        }
        Ok(found)
    }

    fn find_in(&mut self, directory: Entry, name: &str) -> io::Result<Option<Entry>> {
        Ok(self.records(directory)?.into_iter().find(|(found, _)| found.eq_ignore_ascii_case(name)).map(|(_, e)| e))
    }

    fn find(&mut self, path: &str) -> io::Result<Option<Entry>> {
        let mut entry = self.root;
        for part in path.split('/') {
            if !entry.directory {
                return Ok(None);
            }
            match self.find_in(entry, part)? {
                Some(found) => entry = found,
                None => return Ok(None),
            }
        }
        Ok(Some(entry))
    }

    pub fn list_dir(&mut self, path: &str) -> io::Result<Vec<String>> {
        match self.find(path)? {
            Some(entry) if entry.directory => Ok(self
                .records(entry)?
                .into_iter()
                .filter(|(name, entry)| entry.directory && !name.is_empty())
                .map(|(name, _)| name)
                .collect()),
            _ => Ok(Vec::new()),
        }
    }

    pub fn read_file(&mut self, path: &str) -> io::Result<Option<Vec<u8>>> {
        match self.find(path)? {
            Some(entry) if !entry.directory => self.read_extent(entry).map(Some),
            _ => Ok(None),
        }
    }
}

pub fn parse_sfo(bytes: &[u8]) -> io::Result<HashMap<String, String>> {
    if bytes.len() < 20 || &bytes[0..4] != b"\0PSF" {
        return Err(invalid("not a PARAM.SFO file"));
    }
    let keys = le32(bytes, 8) as usize;
    let data = le32(bytes, 12) as usize;
    let count = le32(bytes, 16) as usize;
    let mut values = HashMap::new();
    for index in 0..count {
        let at = 20 + index * 16;
        if at + 16 > bytes.len() {
            return Err(invalid("a broken PARAM.SFO file"));
        }
        let key_at = keys + le16(bytes, at) as usize;
        let format = le16(bytes, at + 2);
        let length = le32(bytes, at + 4) as usize;
        let value_at = data + le32(bytes, at + 12) as usize;
        let key_end = bytes.get(key_at..).and_then(|rest| rest.iter().position(|&b| b == 0));
        let (Some(key_end), Some(value)) = (key_end, bytes.get(value_at..value_at + length)) else {
            return Err(invalid("a broken PARAM.SFO file"));
        };
        let key = String::from_utf8_lossy(&bytes[key_at..key_at + key_end]).into_owned();
        let value = match format {
            0x0204 | 0x0004 => {
                let end = value.iter().position(|&b| b == 0).unwrap_or(value.len());
                String::from_utf8_lossy(&value[..end]).into_owned()
            }
            0x0404 if length == 4 => le32(value, 0).to_string(),
            _ => continue,
        };
        values.insert(key, value);
    }
    Ok(values)
}

#[derive(Debug, Clone)]
pub struct Disc {
    pub title_id: String,
    pub version: String,
    pub background: Option<Vec<u8>>,
    pub icon: Option<Vec<u8>>,
    pub trophies: Vec<trophies::Set>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum DiscError {
    Unreadable(String),
    NotPs3Game,
    OtherGame(String),
}

impl fmt::Display for DiscError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            DiscError::Unreadable(reason) => write!(f, "The disc image cannot be read: {reason}"),
            DiscError::NotPs3Game => f.write_str("This is not a PS3 game disc image"),
            DiscError::OtherGame(id) => write!(f, "This disc image is {id}, not God of War Collection ({TITLE_ID})"),
        }
    }
}

pub fn read_disc<R: Read + Seek>(reader: R) -> Result<Disc, DiscError> {
    let unreadable = |error: io::Error| DiscError::Unreadable(error.to_string());
    let mut image = Image::new(reader).map_err(unreadable)?;
    let sfo = image.read_file("PS3_GAME/PARAM.SFO").map_err(unreadable)?.ok_or(DiscError::NotPs3Game)?;
    let values = parse_sfo(&sfo).map_err(|_| DiscError::NotPs3Game)?;
    let title_id = values.get("TITLE_ID").cloned().ok_or(DiscError::NotPs3Game)?;
    if title_id != TITLE_ID {
        return Err(DiscError::OtherGame(title_id));
    }
    let version = values.get("APP_VER").or_else(|| values.get("VERSION")).cloned().unwrap_or_default();
    let background = image.read_file("PS3_GAME/PIC1.PNG").ok().flatten();
    let icon = image.read_file("PS3_GAME/ICON0.PNG").ok().flatten();
    let mut sets = Vec::new();
    for comm in image.list_dir("PS3_GAME/TROPDIR").unwrap_or_default() {
        if let Ok(Some(pack)) = image.read_file(&format!("PS3_GAME/TROPDIR/{comm}/TROPHY.TRP"))
            && let Ok(set) = trophies::parse_trp(&comm, &pack)
        {
            sets.push(set);
        }
    }
    sets.sort_by(|a, b| a.comm.cmp(&b.comm));
    Ok(Disc { title_id, version, background, icon, trophies: sets })
}

pub fn open_disc(path: &Path) -> Result<Disc, DiscError> {
    let file = File::open(path).map_err(|error| DiscError::Unreadable(error.to_string()))?;
    read_disc(BufReader::new(file))
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    fn sfo(entries: &[(&str, &str)]) -> Vec<u8> {
        let keys_at = 20 + entries.len() * 16;
        let mut keys = Vec::new();
        let mut data = Vec::new();
        let mut table = Vec::new();
        for (key, value) in entries {
            let key_offset = keys.len() as u16;
            keys.extend_from_slice(key.as_bytes());
            keys.push(0);
            let data_offset = data.len() as u32;
            let length = value.len() as u32 + 1;
            data.extend_from_slice(value.as_bytes());
            data.extend_from_slice(&[0, 0, 0, 0]);
            table.extend_from_slice(&key_offset.to_le_bytes());
            table.extend_from_slice(&0x0204u16.to_le_bytes());
            table.extend_from_slice(&length.to_le_bytes());
            table.extend_from_slice(&(length + 3).to_le_bytes());
            table.extend_from_slice(&data_offset.to_le_bytes());
        }
        let data_at = keys_at + keys.len();
        let mut bytes = b"\0PSF".to_vec();
        bytes.extend_from_slice(&0x0101u32.to_le_bytes());
        bytes.extend_from_slice(&(keys_at as u32).to_le_bytes());
        bytes.extend_from_slice(&(data_at as u32).to_le_bytes());
        bytes.extend_from_slice(&(entries.len() as u32).to_le_bytes());
        bytes.extend_from_slice(&table);
        bytes.extend_from_slice(&keys);
        bytes.extend_from_slice(&data);
        bytes
    }

    struct Builder {
        bytes: Vec<u8>,
    }

    impl Builder {
        fn new() -> Builder {
            let mut builder = Builder { bytes: vec![0; 40 * SECTOR as usize] };
            let at = 16 * SECTOR as usize;
            builder.bytes[at] = 1;
            builder.bytes[at + 1..at + 6].copy_from_slice(b"CD001");
            builder
        }

        fn put32(&mut self, at: usize, value: u32) {
            self.bytes[at..at + 4].copy_from_slice(&value.to_le_bytes());
            self.bytes[at + 4..at + 8].copy_from_slice(&value.to_be_bytes());
        }

        fn record(&mut self, at: usize, name: &[u8], extent: u32, size: u32, directory: bool) -> usize {
            let length = 33 + name.len() + (name.len() + 1) % 2;
            self.bytes[at] = length as u8;
            self.put32(at + 2, extent);
            self.put32(at + 10, size);
            self.bytes[at + 25] = if directory { 2 } else { 0 };
            self.bytes[at + 32] = name.len() as u8;
            self.bytes[at + 33..at + 33 + name.len()].copy_from_slice(name);
            at + length
        }

        fn root(&mut self, extent: u32) {
            self.record(16 * SECTOR as usize + 156, &[0], extent, SECTOR as u32, true);
        }

        fn file(&mut self, extent: u32, contents: &[u8]) {
            let at = extent as usize * SECTOR as usize;
            self.bytes[at..at + contents.len()].copy_from_slice(contents);
        }
    }

    fn disc_image(title_id: &str, with_art: bool) -> Vec<u8> {
        let mut image = Builder::new();
        image.root(20);
        let at = image.record(20 * SECTOR as usize, &[0], 20, SECTOR as u32, true);
        let at = image.record(at, &[1], 20, SECTOR as u32, true);
        image.record(at, b"PS3_GAME", 21, SECTOR as u32, true);
        let param = sfo(&[("APP_VER", "02.00"), ("TITLE", "God of War"), ("TITLE_ID", title_id)]);
        let mut at = image.record(21 * SECTOR as usize, &[0], 21, SECTOR as u32, true);
        at = image.record(at, b"PARAM.SFO;1", 22, param.len() as u32, false);
        if with_art {
            at = image.record(at, b"ICON0.PNG;1", 23, 4, false);
            image.record(at, b"PIC1.PNG;1", 24, 5, false);
        }
        image.file(22, &param);
        image.file(23, b"icon");
        image.file(24, b"cover");
        image.bytes
    }

    #[test]
    fn reads_the_collection_disc() {
        let disc = read_disc(Cursor::new(disc_image(TITLE_ID, true))).unwrap();
        assert_eq!(disc.title_id, TITLE_ID);
        assert_eq!(disc.version, "02.00");
        assert_eq!(disc.icon.as_deref(), Some(&b"icon"[..]));
        assert_eq!(disc.background.as_deref(), Some(&b"cover"[..]));
    }

    #[test]
    fn art_is_optional() {
        let disc = read_disc(Cursor::new(disc_image(TITLE_ID, false))).unwrap();
        assert!(disc.icon.is_none() && disc.background.is_none());
    }

    #[test]
    fn refuses_another_game() {
        let error = read_disc(Cursor::new(disc_image("BLUS12345", true))).unwrap_err();
        assert_eq!(error, DiscError::OtherGame("BLUS12345".to_string()));
    }

    #[test]
    fn refuses_a_disc_without_a_ps3_game() {
        let mut image = Builder::new();
        image.root(20);
        image.record(20 * SECTOR as usize, &[0], 20, SECTOR as u32, true);
        assert_eq!(read_disc(Cursor::new(image.bytes)).unwrap_err(), DiscError::NotPs3Game);
    }

    #[test]
    fn refuses_a_file_that_is_no_disc_image() {
        let error = read_disc(Cursor::new(vec![0u8; 40 * SECTOR as usize])).unwrap_err();
        assert!(matches!(error, DiscError::Unreadable(_)));
        let error = read_disc(Cursor::new(vec![0u8; 100])).unwrap_err();
        assert!(matches!(error, DiscError::Unreadable(_)));
    }

    #[test]
    fn names_drop_the_version_and_the_dot() {
        assert_eq!(plain_name(b"PARAM.SFO;1"), "PARAM.SFO");
        assert_eq!(plain_name(b"USRDIR.;1"), "USRDIR");
        assert_eq!(plain_name(b"ps3_game"), "ps3_game");
        assert_eq!(plain_name(&[0]), "");
        assert_eq!(plain_name(&[1]), "");
    }

    #[test]
    fn reads_number_values_from_param_sfo() {
        let mut bytes = sfo(&[("TITLE_ID", TITLE_ID)]);
        bytes[20 + 2..20 + 4].copy_from_slice(&0x0404u16.to_le_bytes());
        bytes[20 + 4..20 + 8].copy_from_slice(&4u32.to_le_bytes());
        let values = parse_sfo(&bytes).unwrap();
        assert_eq!(values["TITLE_ID"], u32::from_le_bytes(*b"BCUS").to_string());
        assert!(parse_sfo(b"PSF\0").is_err());
    }
}
