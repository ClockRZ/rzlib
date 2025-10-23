#include <stdio.h>
#include <string.h>

#include "rz_base64.h"

int main(int argc, const char * argv[])
{
    char str1[10] = "bcdefg";
    char str2[20] = {0}; //注意长度要给够
    int len = 0;
    rz_base64_encode(str1,(int)strlen(str1),str2,&len);
    printf("%s, len = %d\n", str2, len);

    char str3[10] = {0};
    rz_base64_decode(str2, (int)strlen(str2), str3, &len);

    printf("%s, len = %d\n", str3, len);

    return 0;
}