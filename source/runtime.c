// Console startup adapted from libnx runtime/init.c (see LICENSE-libnx.txt).
// All artwork and sound are linked into the executable. No filesystem service,
// SD device, working directory, RomFS or external configuration is needed.
#include <switch.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

extern u32 __nx_applet_type;
void __libnx_init_time(void);
void __nx_win_init(void);
#ifdef GL_BUILD
bool __libnx_hosversion_is_set(void);
#endif

static void require_ok(Result result) {
    if (R_FAILED(result)) diagAbortWithResult(result);
}

void __appInit(void) {
    require_ok(smInitialize());
#ifdef GL_BUILD
    if (!__libnx_hosversion_is_set())
#else
    if (hosversionGet() == 0)
#endif
    {
        if (R_SUCCEEDED(setsysInitialize())) {
            SetSysFirmwareVersion fw;
            if (R_SUCCEEDED(setsysGetFirmwareVersion(&fw)))
                hosversionSet(MAKEHOSVERSION(fw.major,fw.minor,fw.micro));
            setsysExit();
        }
    }
    require_ok(appletInitialize());
    if (__nx_applet_type != AppletType_None) require_ok(hidInitialize());
    require_ok(timeInitialize());
    __libnx_init_time();
#ifdef GL_BUILD
    // Set policy before constructors, window setup and the first EGL call.
    if (setenv("MESA_SHADER_CACHE_DISABLE","true",1) ||
        setenv("MESA_LOG","null",1) ||
        setenv("MESA_DEBUG","silent",1) ||
        setenv("EGL_LOG_LEVEL","fatal",1) ||
        unsetenv("MESA_LOG_FILE") || unsetenv("MESA_LOG_FILE_AUTO"))
        exit(1);
#endif
    __nx_win_init();
}

// Keep the SDK's normal GPU/window and service cleanup. There is no FS
// session to close, and no registered device to unmount.
Result __wrap_fsdevUnmountAll(void) { return 0; }
void __wrap_fsExit(void) {}

#ifdef GL_BUILD
// The static graphics stack may probe SD profile flags independently of
// Mesa's cache settings. Decline file opens before reaching a device.
FILE *__wrap_fopen(const char *path, const char *mode) {
    (void)path; (void)mode; errno=ENOENT; return NULL;
}
int __wrap_open(const char *path, int flags, ...) {
    (void)path; (void)flags; errno=ENOENT; return -1;
}
int __wrap__open_r(struct _reent *r, const char *path, int flags, int mode) {
    (void)path; (void)flags; (void)mode; r->_errno=ENOENT; return -1;
}
#endif

#ifdef GL_BUILD
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

// Reject optional cache directory setup, probes and cleanup as well.
DIR *__wrap_opendir(const char *p) { (void)p; errno=ENOENT; return NULL; }
int __wrap_stat(const char *p, struct stat *s) {
    (void)p; (void)s; errno=ENOENT; return -1;
}
int __wrap_lstat(const char *p, struct stat *s) { return __wrap_stat(p,s); }
int __wrap_access(const char *p,int mode) {
    (void)p; (void)mode; errno=ENOENT; return -1;
}
ssize_t __wrap_readlink(const char *p,char *out,size_t n) {
    (void)p; (void)out; (void)n; errno=ENOENT; return -1;
}
char *__wrap_realpath(const char *p,char *out) {
    (void)p; (void)out; errno=ENOENT; return NULL;
}
int __wrap_mkdir(const char *p,mode_t mode) {
    (void)p; (void)mode; errno=EROFS; return -1;
}
int __wrap_unlink(const char *p) { (void)p; errno=EROFS; return -1; }
int __wrap_rmdir(const char *p) { return __wrap_unlink(p); }
int __wrap_rename(const char *p,const char *q) {
    (void)q; return __wrap_unlink(p);
}
int __wrap_mkstemps(char *p,int suffix) {
    (void)suffix; return __wrap_unlink(p);
}
#endif

// ZemTest has no console streams or writable files. This affects only the
// executable's own linked stdio, never system or emulator logging.
#include <sys/types.h>
ssize_t __wrap__write_r(struct _reent *r,int fd,const void *buf,size_t len) {
    (void)fd; (void)buf; (void)len;
    r->_errno=EBADF;
    return -1;
}
