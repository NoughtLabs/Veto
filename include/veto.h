#ifndef VETO_H
#define VETO_H

typedef enum {
    VETO_MODE_STRICT = 0,
    VETO_MODE_PERMISSIVE,
    VETO_MODE_OFF
} VetoMode;

void veto_client_init(void);
void veto_server_init(VetoMode mode);

#endif