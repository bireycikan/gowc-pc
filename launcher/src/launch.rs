use std::io;
use std::os::windows::io::AsRawHandle;
use std::os::windows::process::CommandExt;
use std::path::{Path, PathBuf};
use std::process::{Child, Command, ExitStatus};
use std::ptr;

use windows_sys::Win32::Foundation::{CloseHandle, HANDLE, INVALID_HANDLE_VALUE};
use windows_sys::Win32::System::IO::{CreateIoCompletionPort, GetQueuedCompletionStatus, OVERLAPPED};
use windows_sys::Win32::System::JobObjects::{
    AssignProcessToJobObject, CreateJobObjectW, JOBOBJECT_ASSOCIATE_COMPLETION_PORT,
    JobObjectAssociateCompletionPortInformation, SetInformationJobObject,
};

pub const GAME: &str = "gamesel.exe";

const CREATE_NO_WINDOW: u32 = 0x0800_0000;
const INFINITE: u32 = u32::MAX;
const JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO: u32 = 4;
const JOB_OBJECT_MSG_ABNORMAL_EXIT_PROCESS: u32 = 8;

pub fn launcher_folder() -> PathBuf {
    std::env::current_exe()
        .ok()
        .and_then(|exe| exe.parent().map(Path::to_path_buf))
        .unwrap_or_else(|| PathBuf::from("."))
}

pub fn game_command(folder: &Path, disc: &Path) -> Command {
    let mut command = Command::new(folder.join(GAME));
    command.env("GOWC_DISC", disc).current_dir(folder).creation_flags(CREATE_NO_WINDOW);
    command
}

// The game-select menu starts the game it picks and then ends, so the game counts as running until every process
// it started has ended: they are all in one job, whose completion port says when the last one is gone.
struct Job {
    job: HANDLE,
    port: HANDLE,
}

// SAFETY: the handles are owned by the job alone and kernel handles may be used from any thread.
unsafe impl Send for Job {}

impl Job {
    fn new() -> Option<Job> {
        // SAFETY: plain Win32 calls; every handle made here is closed by Drop.
        unsafe {
            let job = CreateJobObjectW(ptr::null(), ptr::null());
            if job.is_null() {
                return None;
            }
            let port = CreateIoCompletionPort(INVALID_HANDLE_VALUE, ptr::null_mut(), 0, 1);
            let job = Job { job, port };
            if port.is_null() {
                return None;
            }
            let link = JOBOBJECT_ASSOCIATE_COMPLETION_PORT { CompletionKey: ptr::null_mut(), CompletionPort: port };
            let size = size_of::<JOBOBJECT_ASSOCIATE_COMPLETION_PORT>() as u32;
            if SetInformationJobObject(
                job.job,
                JobObjectAssociateCompletionPortInformation,
                (&raw const link).cast(),
                size,
            ) == 0
            {
                return None;
            }
            Some(job)
        }
    }

    fn adopt(&self, child: &Child) -> bool {
        // SAFETY: the child's handle stays open while `child` lives.
        unsafe { AssignProcessToJobObject(self.job, child.as_raw_handle()) != 0 }
    }

    // waits until no process is left in the job; true when one of them ended abnormally (a crash)
    fn wait_empty(&self) -> bool {
        let mut crashed = false;
        loop {
            let mut message = 0u32;
            let mut key = 0usize;
            let mut overlapped: *mut OVERLAPPED = ptr::null_mut();
            // SAFETY: the port is open; the out pointers are valid locals.
            let ok = unsafe { GetQueuedCompletionStatus(self.port, &mut message, &mut key, &mut overlapped, INFINITE) };
            if ok == 0 {
                return crashed;
            }
            match message {
                JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO => return crashed,
                JOB_OBJECT_MSG_ABNORMAL_EXIT_PROCESS => crashed = true,
                _ => {}
            }
        }
    }
}

impl Drop for Job {
    fn drop(&mut self) {
        // SAFETY: both handles were made by Job::new and are closed once.
        unsafe {
            if !self.port.is_null() {
                CloseHandle(self.port);
            }
            CloseHandle(self.job);
        }
    }
}

pub struct Running {
    child: Child,
    job: Option<Job>,
}

pub fn start_game(folder: &Path, disc: &Path) -> io::Result<Running> {
    if !folder.join(GAME).is_file() {
        return Err(io::Error::new(io::ErrorKind::NotFound, format!("{GAME} is not next to the launcher")));
    }
    let child = game_command(folder, disc).spawn()?;
    let job = Job::new().filter(|job| job.adopt(&child));
    Ok(Running { child, job })
}

impl Running {
    pub fn wait(mut self) -> Option<String> {
        let status = self.child.wait();
        let crashed = self.job.as_ref().is_some_and(Job::wait_empty);
        ending(status, crashed)
    }
}

pub fn ending(status: io::Result<ExitStatus>, crashed: bool) -> Option<String> {
    match status {
        Ok(status) if status.success() && !crashed => None,
        Ok(status) if status.success() => Some(
            "The game ended unexpectedly; the logs next to the launcher (gamesel.log, gow1.log, gow2.log) say why"
                .to_string(),
        ),
        Ok(status) => Some(match status.code() {
            Some(code) => format!(
                "The game ended with exit code {code}; the logs next to the launcher (gamesel.log, gow1.log, gow2.log) say why"
            ),
            None => "The game ended without an exit code".to_string(),
        }),
        Err(error) => Some(format!("The game cannot be waited for: {error}")),
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::os::windows::process::ExitStatusExt;

    #[test]
    fn starts_the_game_next_to_the_launcher_with_the_disc() {
        let folder = Path::new("C:\\port");
        let command = game_command(folder, Path::new("D:\\G\u{00fc}n.iso"));
        assert_eq!(command.get_program(), folder.join(GAME).as_os_str());
        assert_eq!(command.get_args().count(), 0);
        let disc = command.get_envs().find(|(name, _)| *name == "GOWC_DISC").and_then(|(_, value)| value);
        assert_eq!(disc, Some(Path::new("D:\\G\u{00fc}n.iso").as_os_str()));
        assert_eq!(command.get_current_dir(), Some(folder));
    }

    #[test]
    fn a_missing_game_is_an_error() {
        let folder = std::env::temp_dir().join(format!("gowc-launcher-empty-{}", std::process::id()));
        std::fs::create_dir_all(&folder).unwrap();
        let error = start_game(&folder, Path::new("disc.iso")).err().unwrap();
        assert_eq!(error.kind(), io::ErrorKind::NotFound);
        std::fs::remove_dir_all(&folder).unwrap();
    }

    #[test]
    fn a_clean_exit_says_nothing() {
        assert_eq!(ending(Ok(ExitStatus::from_raw(0)), false), None);
        assert!(ending(Ok(ExitStatus::from_raw(0)), true).unwrap().contains("unexpectedly"));
        let failed = ending(Ok(ExitStatus::from_raw(3)), false).unwrap();
        assert!(failed.contains("exit code 3"));
        assert!(ending(Err(io::Error::other("gone")), false).unwrap().contains("gone"));
    }

    #[test]
    fn waits_for_what_the_started_process_starts() {
        let job = Job::new().unwrap();
        let mut command = Command::new("cmd");
        // the first ping leaves time to put cmd in the job; the second one outlives cmd, as a game outlives gamesel
        command.raw_arg("/c ping -n 2 127.0.0.1 >nul & start /b ping -n 3 127.0.0.1 >nul");
        let started = std::time::Instant::now();
        let mut child = command.creation_flags(CREATE_NO_WINDOW).spawn().unwrap();
        assert!(job.adopt(&child));
        let _ = child.wait();
        let first = started.elapsed();
        assert!(!job.wait_empty());
        assert!(started.elapsed() >= first + std::time::Duration::from_millis(1000));
    }
}
