set(SRC_DIR ${CMAKE_CURRENT_LIST_DIR})

# GameMaker iOS integration (optional)
set(EXT_GM_XCODEPROJ_OVERRIDE "/ABS/PATH/TO/GAME.xcodeproj" CACHE STRING "" FORCE)
set(EXT_GM_APP_TARGET_OVERRIDE "" CACHE STRING "" FORCE)

# Public headers of the iOS xcframework
set(EXT_PUBLIC_HEADERS_IOS
    "${CMAKE_SOURCE_DIR}/src/ios/${PROJECT_NAME}_ios.h;${CMAKE_SOURCE_DIR}/code_gen/ios/${PROJECT_NAME}Internal_ios.h"
    CACHE STRING "Semicolon-separated list of public headers to embed in the iOS xcframework")
set(EXT_PUBLIC_HEADERS_TVOS "" CACHE STRING "Semicolon-separated list of public headers to embed in the tvOS xcframework")

# The core is the same everywhere; each platform has one file
file(GLOB TARGET_SRCS CONFIGURE_DEPENDS "${SRC_DIR}/native/*.cpp" "${SRC_DIR}/core/*.cpp")
if(EXTGEN_IS_IOS)
  list(APPEND TARGET_SRCS "${SRC_DIR}/ios/${PROJECT_NAME}_ios.mm" "${SRC_DIR}/platform/mm_none.cpp")
elseif(ANDROID)
  list(APPEND TARGET_SRCS "${SRC_DIR}/platform/mm_none.cpp")
  # Android 15+ devices with 16 KB memory pages (required by Google Play)
  target_link_options(${PROJECT_NAME} PRIVATE "-Wl,-z,max-page-size=16384")
elseif(WIN32)
  list(APPEND TARGET_SRCS "${SRC_DIR}/platform/mm_win.cpp")
  target_link_libraries(${PROJECT_NAME} PRIVATE user32 hid cfgmgr32)
  target_compile_definitions(${PROJECT_NAME} PRIVATE UNICODE _UNICODE)
elseif(APPLE)
  list(APPEND TARGET_SRCS "${SRC_DIR}/platform/mm_mac.mm")
  set_source_files_properties("${SRC_DIR}/platform/mm_mac.mm" TARGET_DIRECTORY ${PROJECT_NAME} PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
  target_link_libraries(${PROJECT_NAME} PRIVATE "-framework AppKit" "-framework IOKit" "-framework CoreFoundation" "-framework Carbon" "-framework ApplicationServices")
else()
  list(APPEND TARGET_SRCS "${SRC_DIR}/platform/mm_linux.cpp")
  find_package(Threads REQUIRED)
  # libX11, libXi and libXfixes are opened at run time (dlopen): the library loads without them
  target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
endif()
target_sources(${PROJECT_NAME} PRIVATE ${TARGET_SRCS})
target_include_directories(${PROJECT_NAME} PRIVATE "${SRC_DIR}" "${SRC_DIR}/native" "${SRC_DIR}/core")
