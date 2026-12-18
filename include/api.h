#ifndef AURORA_API_H
#define AURORA_API_H

#ifdef __cplusplus
extern "C" {
#endif

void aurora_init();
void aurora_apply(int profile);
void aurora_restore();
int aurora_status();

#ifdef __cplusplus
}
#endif

#endif // AURORA_API_H