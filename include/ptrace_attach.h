#ifndef PTRACE_ATTACH_H
#define PTRACE_ATTACH_H

#ifdef __cplusplus
extern "C" {
#endif

bool ptrace_attach_process(int pid);
bool ptrace_detach_process(int pid);
bool ptrace_suspend_all_threads(int pid);
bool ptrace_resume_all_threads(int pid);

#ifdef __cplusplus
}
#endif

#endif // PTRACE_ATTACH_H