#ifndef FIM_TYPES_H
#define FIM_TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <time.h>

#define FIM_MAX_PATH 4096
#define FIM_SHA256_HEX_LEN 65
#define FIM_MAX_NOTE 256

typedef enum {
    STATUS_NEW = 0,
    STATUS_VERIFIED,
    STATUS_FALSE_POSITIVE
} IncidentStatus;

typedef enum {
    CHANGE_CONTENT_HASH = 0,
    CHANGE_PERMISSIONS,
    CHANGE_OWNER,
    CHANGE_FILE_DELETED,
    CHANGE_FILE_ADDED
} ChangeType;

typedef struct {
    char path[FIM_MAX_PATH];
    mode_t mode;
    uid_t uid;
    off_t size;
    ino_t inode;
    time_t mtime;
    char sha256[FIM_SHA256_HEX_LEN];
} FileRecord;

typedef struct {
    uint32_t id;
    char path[FIM_MAX_PATH];
    ChangeType type;
    uint8_t severity;
    IncidentStatus status;
    time_t detected_at;
    char note[FIM_MAX_NOTE];
} IncidentRecord;

typedef struct {
    FileRecord *baseline;
    size_t baseline_count;
    size_t baseline_cap;

    IncidentRecord *incidents;
    size_t incident_count;
    size_t incident_cap;
    uint32_t next_incident_id;
} AppState;

#endif /* FIM_TYPES_H */
