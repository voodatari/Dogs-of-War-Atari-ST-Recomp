/* util.c - host utilities (Windows): time, log, paths and files. */
#include "host.h"
#include "port.h"
#include <stdarg.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <errno.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#endif
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <stdlib.h>
#endif

/* Seconds on a high-resolution monotonic clock. */
double now_s(void) {
#ifdef _WIN32
    static LARGE_INTEGER f;
    LARGE_INTEGER c;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
#else
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t) != 0)
        return 0.0;
    return (double)t.tv_sec + (double)t.tv_nsec / 1000000000.0;
#endif
}

#ifdef _WIN32
/* Precise wait: a high-resolution timer (Windows 10 1803+) per thread; if it does not exist Sleep is used (1 ms
 * resolution with timeBeginPeriod, or 15 ms if the system limits it). */
static __thread HANDLE hr_timer = NULL;
static __thread int hr_tried = 0;
/* The high-resolution waitable timer of the calling thread (made on first use; NULL if the system has none). */
static HANDLE get_timer(void) {
    if (!hr_tried) {
        hr_tried = 1;
        hr_timer = CreateWaitableTimerExW(NULL, NULL, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */,
                                          0x1F0003 /* TIMER_ALL_ACCESS */);
    }
    return hr_timer;
}
#endif
/* 1 if the event (HANDLE) was signaled before ms; ev may be NULL = just sleep */
int wait_event_ms(void *ev, double ms) {
#ifdef _WIN32
    HANDLE t = get_timer();
    if (ms <= 0)
        return ev ? WaitForSingleObject((HANDLE)ev, 0) == WAIT_OBJECT_0 : 0;
    if (t) {
        LARGE_INTEGER due;
        due.QuadPart = -(LONGLONG)(ms * 10000.0);
        SetWaitableTimer(t, &due, 0, NULL, NULL, FALSE);
        if (ev) {
            HANDLE h[2] = {(HANDLE)ev, t};
            return WaitForMultipleObjects(2, h, FALSE, INFINITE) == WAIT_OBJECT_0;
        }
        WaitForSingleObject(t, INFINITE);
        return 0;
    }
    if (ev)
        return WaitForSingleObject((HANDLE)ev, (DWORD)(ms + 0.999)) == WAIT_OBJECT_0;
    Sleep((DWORD)(ms + 0.5));
    return 0;
#else
    if (ms <= 0)
        return ev ? port_event_wait((PortEvent *)ev, 0) : 0;
    unsigned timeout = ms >= (double)UINT_MAX ? UINT_MAX : (unsigned)(ms + 0.999);
    if (ev)
        return port_event_wait((PortEvent *)ev, timeout);
    sleep_ms(ms);
    return 0;
#endif
}
/* Sleeps ms milliseconds, precisely (a high-resolution timer, not the 15 ms tick of Sleep). */
void sleep_ms(double ms) {
#ifdef _WIN32
    if (ms <= 0) {
        Sleep(0);
        return;
    }
    wait_event_ms(NULL, ms);
#else
    if (ms <= 0)
        return;
    struct timespec req;
    req.tv_sec = (time_t)(ms / 1000.0);
    req.tv_nsec = (long)((ms - (double)req.tv_sec * 1000.0) * 1000000.0);
    while (nanosleep(&req, &req) != 0 && errno == EINTR) {
    }
#endif
}

static FILE *logf_ = NULL;
/* to the error.log file only (informational notices that must not go to the console) */
void host_log_file(const char *fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (!logf_) {
        char p[600];
        const char *user_dir = user_data_dir();
        path_join(p, sizeof p, user_dir ? user_dir : app_dir(), "error.log");
        logf_ = fopen(p, "a");
    }
    if (logf_) {
        fprintf(logf_, "%s\n", buf);
        fflush(logf_);
    }
}
#ifdef __APPLE__
static int mac_bundle = 0; /* the program runs from inside DogsOfWar.app (set by app_dir) */
/* 1 when the program runs from inside the macOS app (whose files must not be written), else 0. */
int mac_app_bundle(void) {
    app_dir();
    return mac_bundle;
}
#endif

/* The folder where the program writes (options, saves, error.log), when it is not the program's own folder:
 * DOW_USER_DIR (the Linux AppImage sets it), else RECOMPLAUNCHER_DATA (started by RecompLauncher: the game's {data}
 * folder, which the launcher backs up and keeps through updates), else, inside the macOS app,
 * ~/Library/Application Support/Dogs of War. NULL when none applies: everything next to the program, as always. */
const char *user_data_dir(void) {
    static char dir[600];
    static int done = 0;
    if (!done) {
        done = 1;
        const char *e = getenv("DOW_USER_DIR");
        if (!e || !e[0])
            e = getenv("RECOMPLAUNCHER_DATA");
        if (e && e[0])
            snprintf(dir, sizeof dir, "%s", e);
#ifdef __APPLE__
        else if (mac_app_bundle()) {
            const char *home = getenv("HOME");
            char support[600];
            snprintf(support, sizeof support, "%s/Library/Application Support", home && home[0] ? home : ".");
            port_mkdir(support);
            snprintf(dir, sizeof dir, "%s/Dogs of War", support);
        }
#endif
        if (dir[0] && !dir_exists(dir))
            port_mkdir(dir);
    }
    return dir[0] ? dir : NULL;
}

/* Writes a message to the console (if there is one) and to error.log next to the program. */
void host_log(const char *fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    fprintf(stderr, "[dow] %s\n", buf);
    fflush(stderr);
    if (!logf_) {
        char p[600];
        const char *user_dir = user_data_dir();
        path_join(p, sizeof p, user_dir ? user_dir : app_dir(), "error.log");
        logf_ = fopen(p, "a");
    }
    if (logf_) {
        fprintf(logf_, "%s\n", buf);
        fflush(logf_);
    }
}

/* The folder of the executable. */
const char *app_dir(void) {
    static char dir[600];
    if (!dir[0]) {
#ifdef _WIN32
        char p[600];
        DWORD n = GetModuleFileNameA(NULL, p, sizeof p);
        while (n > 0 && p[n - 1] != 0x5C && p[n - 1] != '/')
            n--;
        if (n > 0)
            n--;
        p[n] = 0;
        snprintf(dir, sizeof dir, "%s", p);
#elif defined(__APPLE__)
        /* inside Dogs of War.app the program is in Contents/MacOS and what comes with it (data, shaders, music,
         * default.json) in Contents/Resources: that is the "program folder" */
        char raw[1024], real[PATH_MAX];
        uint32_t sz = sizeof raw;
        if (_NSGetExecutablePath(raw, &sz) == 0 && realpath(raw, real)) {
            snprintf(dir, sizeof dir, "%s", real);
            char *slash = strrchr(dir, '/');
            if (slash)
                *slash = 0;
        } else
            snprintf(dir, sizeof dir, ".");
        size_t l = strlen(dir), m = strlen("/Contents/MacOS");
        if (l > m && !strcmp(dir + l - m, "/Contents/MacOS")) {
            mac_bundle = 1;
            snprintf(dir + l - strlen("MacOS"), sizeof dir - (l - strlen("MacOS")), "Resources");
        }
#else
        ssize_t n = readlink("/proc/self/exe", dir, sizeof dir - 1);
        if (n > 0) {
            dir[n] = 0;
            char *slash = strrchr(dir, '/');
            if (slash)
                *slash = 0;
        }
#endif
        for (char *c = dir; *c; c++)
            if (*c == 0x5C)
                *c = '/';
    }
    return dir;
}

/* Joins two parts of a path with a slash. */
void path_join(char *out, size_t n, const char *a, const char *b) {
    snprintf(out, n, "%s/%s", a, b);
}

/* Is there a file (not a folder) at that path? */
int file_exists(const char *p) {
#ifdef _WIN32
    DWORD a = GetFileAttributesA(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
#else
    struct stat st;
    return stat(p, &st) == 0 && S_ISREG(st.st_mode);
#endif
}
/* Is there a folder at that path? */
int dir_exists(const char *p) {
#ifdef _WIN32
    DWORD a = GetFileAttributesA(p);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
#else
    struct stat st;
    return stat(p, &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

/* Reads a whole file into a new buffer (NULL on failure); *n = its size. */
uint8_t *read_file(const char *p, size_t *n) {
    FILE *f = fopen(p, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long l = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *b = (uint8_t *)malloc((size_t)l + 1);
    if (!b) {
        fclose(f);
        return NULL;
    }
    size_t r = fread(b, 1, (size_t)l, f);
    fclose(f);
    b[r] = 0;
    if (n)
        *n = r;
    return b;
}
/* Writes a whole file; returns 1 on success. */
int write_file(const char *p, const void *d, size_t n) {
    char tmp[700];
    snprintf(tmp, sizeof tmp, "%s.tmp", p);
    FILE *f = fopen(tmp, "wb");
    if (!f)
        return 0;
    size_t w = fwrite(d, 1, n, f);
    fclose(f);
    if (w != n) {
        remove(tmp);
        return 0;
    }
#ifdef _WIN32
    return MoveFileExA(tmp, p, MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return rename(tmp, p) == 0;
#endif
}
