file(GLOB_RECURSE LIB_SOURCE_FILE
    *.c
)
add_library(rz SHARED ${LIB_SOURCE_FILE})
