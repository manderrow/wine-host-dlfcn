#include <dlfcn.h>

// Windows code calls these through GetProcAddress, so they must use the Windows x64 calling
// convention. winegcc compiles a Winelib DLL's functions with the host's System V convention
// unless told otherwise, which passes arguments in different registers and lets the callee
// clobber rsi and rdi, which are callee-saved on Windows.
#define HOST_DLFCN_EXPORT __attribute__((ms_abi))

HOST_DLFCN_EXPORT void* host_dlopen(const char* name, int flags) {
  return dlopen(name, flags);
}

HOST_DLFCN_EXPORT void host_dlclose(void* handle) {
  dlclose(handle);
}

HOST_DLFCN_EXPORT void* host_dlsym(void* handle, const char* name) {
  return dlsym(handle, name);
}

HOST_DLFCN_EXPORT char* host_dlerror(void) {
  return dlerror();
}
