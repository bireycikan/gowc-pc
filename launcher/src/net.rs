use std::ffi::c_void;
use std::io;
use std::ptr;

use windows_sys::Win32::Networking::WinHttp::{
    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_FLAG_SECURE, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_QUERY_FLAG_NUMBER,
    WINHTTP_QUERY_STATUS_CODE, WinHttpCloseHandle, WinHttpConnect, WinHttpOpen, WinHttpOpenRequest,
    WinHttpQueryHeaders, WinHttpReadData, WinHttpReceiveResponse, WinHttpSendRequest, WinHttpSetTimeouts,
};

const AGENT: &str = "gowc-launcher";
const TIMEOUT_MS: i32 = 30_000;
const CHUNK: usize = 64 * 1024;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Url {
    pub secure: bool,
    pub host: String,
    pub port: u16,
    pub path: String,
}

pub fn parse_url(url: &str) -> Option<Url> {
    let (secure, rest) = if let Some(rest) = url.strip_prefix("https://") {
        (true, rest)
    } else {
        (false, url.strip_prefix("http://")?)
    };
    let (authority, path) = match rest.find('/') {
        Some(at) => (&rest[..at], &rest[at..]),
        None => (rest, "/"),
    };
    let (host, port) = match authority.rsplit_once(':') {
        Some((host, port)) => (host, port.parse().ok()?),
        None => (authority, if secure { 443 } else { 80 }),
    };
    if host.is_empty() || host.contains('@') {
        return None;
    }
    Some(Url { secure, host: host.to_string(), port, path: path.to_string() })
}

fn wide(text: &str) -> Vec<u16> {
    text.encode_utf16().chain(std::iter::once(0)).collect()
}

struct Handle(*mut c_void);

impl Handle {
    fn new(raw: *mut c_void) -> io::Result<Handle> {
        if raw.is_null() { Err(io::Error::last_os_error()) } else { Ok(Handle(raw)) }
    }
}

impl Drop for Handle {
    fn drop(&mut self) {
        unsafe {
            WinHttpCloseHandle(self.0);
        }
    }
}

fn check(ok: i32) -> io::Result<()> {
    if ok == 0 { Err(io::Error::last_os_error()) } else { Ok(()) }
}

fn query_number(request: &Handle, info: u32) -> Option<u64> {
    let mut value = 0u32;
    let mut size = size_of::<u32>() as u32;
    let ok = unsafe {
        WinHttpQueryHeaders(
            request.0,
            info | WINHTTP_QUERY_FLAG_NUMBER,
            ptr::null(),
            (&raw mut value).cast(),
            &mut size,
            ptr::null_mut(),
        )
    };
    (ok != 0).then_some(u64::from(value))
}

pub fn get(url: &str, accept: &str, mut progress: impl FnMut(u64, Option<u64>)) -> io::Result<Vec<u8>> {
    let parsed = parse_url(url)
        .ok_or_else(|| io::Error::new(io::ErrorKind::InvalidInput, format!("not a web address: {url}")))?;
    let session = Handle::new(unsafe {
        WinHttpOpen(wide(AGENT).as_ptr(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, ptr::null(), ptr::null(), 0)
    })?;
    check(unsafe { WinHttpSetTimeouts(session.0, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS) })?;
    let connection = Handle::new(unsafe { WinHttpConnect(session.0, wide(&parsed.host).as_ptr(), parsed.port, 0) })?;
    let flags = if parsed.secure { WINHTTP_FLAG_SECURE } else { 0 };
    let request = Handle::new(unsafe {
        WinHttpOpenRequest(
            connection.0,
            wide("GET").as_ptr(),
            wide(&parsed.path).as_ptr(),
            ptr::null(),
            ptr::null(),
            ptr::null(),
            flags,
        )
    })?;
    let headers = wide(&format!("Accept: {accept}\r\n"));
    check(unsafe { WinHttpSendRequest(request.0, headers.as_ptr(), u32::MAX, ptr::null(), 0, 0, 0) })?;
    check(unsafe { WinHttpReceiveResponse(request.0, ptr::null_mut()) })?;
    let status = query_number(&request, WINHTTP_QUERY_STATUS_CODE).unwrap_or(0);
    if status != 200 {
        return Err(io::Error::other(format!("{} answered with HTTP status {status}", parsed.host)));
    }
    let total = query_number(&request, WINHTTP_QUERY_CONTENT_LENGTH);
    let mut body = Vec::with_capacity(total.unwrap_or(0).min(512 * 1024 * 1024) as usize);
    let mut chunk = vec![0u8; CHUNK];
    loop {
        let mut read = 0u32;
        check(unsafe { WinHttpReadData(request.0, chunk.as_mut_ptr().cast(), CHUNK as u32, &mut read) })?;
        if read == 0 {
            break;
        }
        body.extend_from_slice(&chunk[..read as usize]);
        progress(body.len() as u64, total);
    }
    if let Some(total) = total
        && body.len() as u64 != total
    {
        return Err(io::Error::new(io::ErrorKind::UnexpectedEof, "the download ended early"));
    }
    Ok(body)
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::{BufRead, BufReader, Write};
    use std::net::TcpListener;

    #[test]
    fn splits_web_addresses() {
        assert_eq!(
            parse_url("https://api.github.com/repos/a/b/releases/latest"),
            Some(Url {
                secure: true,
                host: "api.github.com".into(),
                port: 443,
                path: "/repos/a/b/releases/latest".into()
            })
        );
        assert_eq!(
            parse_url("http://127.0.0.1:8123"),
            Some(Url { secure: false, host: "127.0.0.1".into(), port: 8123, path: "/".into() })
        );
        assert_eq!(parse_url("ftp://example.com/x"), None);
        assert_eq!(parse_url("https://user@example.com/x"), None);
        assert_eq!(parse_url("http://host:port/x"), None);
    }

    fn serve_once(status: &'static str, body: Vec<u8>) -> String {
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let port = listener.local_addr().unwrap().port();
        std::thread::spawn(move || {
            let (mut stream, _) = listener.accept().unwrap();
            let mut reader = BufReader::new(stream.try_clone().unwrap());
            let mut line = String::new();
            while reader.read_line(&mut line).unwrap() > 2 {
                line.clear();
            }
            let head = format!("HTTP/1.1 {status}\r\nContent-Length: {}\r\nConnection: close\r\n\r\n", body.len());
            stream.write_all(head.as_bytes()).unwrap();
            stream.write_all(&body).unwrap();
        });
        format!("http://127.0.0.1:{port}/file")
    }

    #[test]
    fn downloads_a_body_and_reports_progress() {
        let body: Vec<u8> = (0..200_000u32).map(|n| n as u8).collect();
        let url = serve_once("200 OK", body.clone());
        let mut last = (0, None);
        let got = get(&url, "*/*", |done, total| last = (done, total)).unwrap();
        assert_eq!(got, body);
        assert_eq!(last, (200_000, Some(200_000)));
    }

    #[test]
    fn a_failed_status_is_an_error() {
        let url = serve_once("404 Not Found", b"missing".to_vec());
        let error = get(&url, "*/*", |_, _| {}).unwrap_err();
        assert!(error.to_string().contains("404"));
    }
}
