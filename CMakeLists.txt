cmake_minimum_required(VERSION 3.23)

project(Wor-DfuUtil
        VERSION 0.0.2
        LANGUAGES C
        DESCRIPTION "")

# ---------- #
#   libusb   #
# ---------- #
find_path(LibusbIncludeDir REQUIRED
        NAMES libusb.h
        PATH_SUFFIXES "include" "libusb" "libusb-1.0")
find_library(LibusbLib REQUIRED
        NAMES libusb-1.0.lib libusb-1.0.dylib
        PATH_SUFFIXES "lib" "lib32" "lib64")

add_library(libusb INTERFACE)
target_link_libraries(libusb
        INTERFACE ${LibusbLib})
target_include_directories(libusb
        INTERFACE ${LibusbIncludeDir})

# ----------- #
#   dfuutil   #
# ----------- #
add_library(dfuutil)
target_sources(dfuutil
        PRIVATE
        src/dfu.c
        src/getopt_win.c
        src/dfu_file.c
        src/dfu_load.c
        src/dfu_util.c
        src/dfuse.c
        src/dfuse_mem.c
        src/dfuutil_vars.c
        src/quirks.c)

target_include_directories(dfuutil
        PUBLIC src)

target_link_libraries(dfuutil
        PUBLIC
        libusb)

target_compile_features(dfuutil
        PUBLIC
        c_std_17)
