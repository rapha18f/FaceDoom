#ifndef FACE_CAMERA_H
#define FACE_CAMERA_H

#ifdef __cplusplus
extern "C" {
#endif

void Face_InitCamera(void);
void Face_CaptureFrame(void);
unsigned char* Face_GetFrameData(int* width, int* height);

#ifdef __cplusplus
}
#endif

#endif