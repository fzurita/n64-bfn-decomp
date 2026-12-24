/* BFN save-state hooks for subsystems which are intentionally not part of
 * the initial port.  The world-snapshot/COG VM layer is excluded; fail these
 * requests explicitly instead of leaving unresolved host symbols or silently
 * reporting a successful load. */
#include <stddef.h>
#include <stdio.h>

int pc_worldsnap_request_save(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (err_buf && err_sz)
        snprintf(err_buf, err_sz, "BFN world snapshots are not enabled (slot %d)", slot);
    (void)path;
    return -1;
}

int pc_worldsnap_request_load(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (err_buf && err_sz)
        snprintf(err_buf, err_sz, "BFN world snapshots are not enabled (slot %d)", slot);
    (void)path;
    return -1;
}
