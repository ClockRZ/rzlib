//
//  rz_base64.h
//
//  Created by guofu on 2025/03/27
//

#pragma once

#if __cplusplus
extern "C"{
#endif

int rz_base64_encode(const char *indata, int inlen, char *outdata, int *outlen);
int rz_base64_decode(const char *indata, int inlen, char *outdata, int *outlen);

#if __cplusplus
}
#endif
