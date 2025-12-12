# FindProtobuf.cmake - Custom find module for Protobuf
# This is a placeholder - typically provided by CMake or vcpkg

find_path(PROTOBUF_INCLUDE_DIR
    NAMES google/protobuf/message.h
    PATHS
        /usr/local/include
        /usr/include
)

find_library(PROTOBUF_LIBRARY
    NAMES protobuf
    PATHS
        /usr/local/lib
        /usr/lib
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Protobuf
    DEFAULT_MSG
    PROTOBUF_INCLUDE_DIR
    PROTOBUF_LIBRARY
)

if(PROTOBUF_FOUND)
    set(PROTOBUF_INCLUDE_DIRS ${PROTOBUF_INCLUDE_DIR})
    set(PROTOBUF_LIBRARIES ${PROTOBUF_LIBRARY})
endif()

