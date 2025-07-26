cmake_minimum_required(VERSION 3.27)

project(7z_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DZ7_EXTERNAL_CODECS)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(ZIP_GROUP_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

set(COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/Common")
set(WIN_SRC_DIR "${ZIP_GROUP_DIR}/CPP/Windows")
set(ZIP_COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Common")
set(AR_COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Common")
set(COMPRESS_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Compress")
set(C_SRC_DIR "${ZIP_GROUP_DIR}/C")
set(CRC_SRC_DIR "${ZIP_GROUP_DIR}/C")
set(CONSOLE_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/UI/Console")
set(PRECOMPILE_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/UI/Console")
set(UI_COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/UI/Common")
set(CONSOLE_C_SRC_DIR "${ZIP_GROUP_DIR}/C")

set(COMMON_SRC 
    ${COMMON_SRC_DIR}/CommandLineParser.cpp
    ${COMMON_SRC_DIR}/CRC.cpp
    ${COMMON_SRC_DIR}/DynLimBuf.cpp
    ${COMMON_SRC_DIR}/IntToString.cpp
    ${COMMON_SRC_DIR}/ListFileUtils.cpp
    ${COMMON_SRC_DIR}/NewHandler.cpp
    ${COMMON_SRC_DIR}/StdInStream.cpp
    ${COMMON_SRC_DIR}/StdOutStream.cpp
    ${COMMON_SRC_DIR}/MyString.cpp
    ${COMMON_SRC_DIR}/StringConvert.cpp
    ${COMMON_SRC_DIR}/StringToInt.cpp
    ${COMMON_SRC_DIR}/UTFConvert.cpp
    ${COMMON_SRC_DIR}/MyVector.cpp
    ${COMMON_SRC_DIR}/Wildcard.cpp
    )

set(WIN_SRC
    ${WIN_SRC_DIR}/DLL.cpp
    ${WIN_SRC_DIR}/ErrorMsg.cpp
    ${WIN_SRC_DIR}/FileDir.cpp
    ${WIN_SRC_DIR}/FileFind.cpp
    ${WIN_SRC_DIR}/FileIO.cpp
    ${WIN_SRC_DIR}/FileLink.cpp
    ${WIN_SRC_DIR}/FileName.cpp
    ${WIN_SRC_DIR}/FileSystem.cpp
    ${WIN_SRC_DIR}/MemoryLock.cpp
    ${WIN_SRC_DIR}/PropVariant.cpp
    ${WIN_SRC_DIR}/PropVariantConv.cpp
    ${WIN_SRC_DIR}/Registry.cpp
    ${WIN_SRC_DIR}/System.cpp
    ${WIN_SRC_DIR}/SystemInfo.cpp
    ${WIN_SRC_DIR}/TimeUtils.cpp
    )

set(ZIP_COMMON_SRC
    ${ZIP_COMMON_SRC_DIR}/CreateCoder.cpp
    ${ZIP_COMMON_SRC_DIR}/FilePathAutoRename.cpp
    ${ZIP_COMMON_SRC_DIR}/FileStreams.cpp
    ${ZIP_COMMON_SRC_DIR}/FilterCoder.cpp
    ${ZIP_COMMON_SRC_DIR}/LimitedStreams.cpp
    ${ZIP_COMMON_SRC_DIR}/MethodProps.cpp
    ${ZIP_COMMON_SRC_DIR}/MultiOutStream.cpp
    ${ZIP_COMMON_SRC_DIR}/ProgressUtils.cpp
    ${ZIP_COMMON_SRC_DIR}/PropId.cpp
    ${ZIP_COMMON_SRC_DIR}/StreamObjects.cpp
    ${ZIP_COMMON_SRC_DIR}/StreamUtils.cpp
    ${ZIP_COMMON_SRC_DIR}/UniqBlocks.cpp
    )

set(AR_COMMON_SRC
    ${AR_COMMON_SRC_DIR}/ItemNameUtils.cpp
    ${AR_COMMON_SRC_DIR}/OutStreamWithCRC.cpp
    )

set(COMPRESS_SRC
    ${COMPRESS_SRC_DIR}/CopyCoder.cpp
    )

set(C_SRC
    ${C_SRC_DIR}/Alloc.c
    ${C_SRC_DIR}/CpuArch.c
    ${C_SRC_DIR}/Sort.c
    ${C_SRC_DIR}/Threads.c
    )

set(CRC_SRC
    ${CRC_SRC_DIR}/7zCrc.c
    ${CRC_SRC_DIR}/7zCrcOpt.c
    )

set(CONSOLE_SRC
    ${CONSOLE_SRC_DIR}/BenchCon.cpp
    ${CONSOLE_SRC_DIR}/ConsoleClose.cpp
    ${CONSOLE_SRC_DIR}/ExtractCallbackConsole.cpp
    ${CONSOLE_SRC_DIR}/HashCon.cpp
    ${CONSOLE_SRC_DIR}/List.cpp
    ${CONSOLE_SRC_DIR}/Main.cpp
    ${CONSOLE_SRC_DIR}/MainAr.cpp
    ${CONSOLE_SRC_DIR}/MainAr.h
    ${CONSOLE_SRC_DIR}/OpenCallbackConsole.cpp
    ${CONSOLE_SRC_DIR}/PercentPrinter.cpp
    ${CONSOLE_SRC_DIR}/UpdateCallbackConsole.cpp
    ${CONSOLE_SRC_DIR}/UserInputUtils.cpp
    )

set(UI_COMMON_SRC
    ${UI_COMMON_SRC_DIR}/ArchiveCommandLine.cpp
    ${UI_COMMON_SRC_DIR}/ArchiveExtractCallback.cpp
    ${UI_COMMON_SRC_DIR}/ArchiveOpenCallback.cpp
    ${UI_COMMON_SRC_DIR}/Bench.cpp
    ${UI_COMMON_SRC_DIR}/DefaultName.cpp
    ${UI_COMMON_SRC_DIR}/EnumDirItems.cpp
    ${UI_COMMON_SRC_DIR}/Extract.cpp
    ${UI_COMMON_SRC_DIR}/ExtractingFilePath.cpp
    ${UI_COMMON_SRC_DIR}/HashCalc.cpp
    ${UI_COMMON_SRC_DIR}/LoadCodecs.cpp
    ${UI_COMMON_SRC_DIR}/OpenArchive.cpp
    ${UI_COMMON_SRC_DIR}/PropIDUtils.cpp
    ${UI_COMMON_SRC_DIR}/SetProperties.cpp
    ${UI_COMMON_SRC_DIR}/SortUtils.cpp
    ${UI_COMMON_SRC_DIR}/TempFiles.cpp
    ${UI_COMMON_SRC_DIR}/Update.cpp
    ${UI_COMMON_SRC_DIR}/UpdateAction.cpp
    ${UI_COMMON_SRC_DIR}/UpdateCallback.cpp
    ${UI_COMMON_SRC_DIR}/UpdatePair.cpp
    ${UI_COMMON_SRC_DIR}/UpdateProduce.cpp
    )

set(CONSOLE_C_SRC
   ${CONSOLE_C_SRC_DIR}/DllSecur.c
   )

set(ZIP_SRC 
   ${COMMON_SRC}
   ${WIN_SRC}
   ${ZIP_COMMON_SRC}
   ${AR_COMMON_SRC}
   ${COMPRESS_SRC}
   ${C_SRC}
   ${CRC_SRC}
   ${CONSOLE_SRC}
   ${UI_COMMON_SRC}
   ${CONSOLE_C_SRC}
   )
source_group(TREE ${ZIP_GROUP_DIR} PREFIX "7zip" FILES ${ZIP_SRC})

if(WIN32 AND USE_PRE_COMPILE)
    set(PRE_COMPILE_H "${PRECOMPILE_SRC_DIR}/StdAfx.h")
    set(PRE_COMPILE_CPP "${PRECOMPILE_SRC_DIR}/StdAfx.cpp")
    set(PRE_COMPILE_SRC
        ${PRE_COMPILE_H}
        ${PRE_COMPILE_CPP}
        )
    source_group(TREE ${ZIP_GROUP_DIR} PREFIX "PreCompile" FILES ${PRE_COMPILE_SRC})
    list(APPEND ZIP_SRC ${PRE_COMPILE_SRC})
endif()

add_library(${PROJECT_NAME} STATIC ${ZIP_SRC})
if(WIN32)
    if (USE_PRE_COMPILE AND EXISTS "${PRE_COMPILE_H}" AND EXISTS "${PRE_COMPILE_CPP}")
        foreach(SEVEN_7ZIP_SRC_FILE_PATH ${ZIP_SRC})
            get_filename_component(FILE_EXT_NAME "${SEVEN_7ZIP_SRC_FILE_PATH}" EXT)
            if(".cpp" STREQUAL "${FILE_EXT_NAME}")
                set_source_files_properties("${SEVEN_7ZIP_SRC_FILE_PATH}" PROPERTIES 
                    COMPILE_FLAGS "/Yu${PRE_COMPILE_H} /FI${PRE_COMPILE_H}"
                    )
            endif()
        endforeach()
        set_source_files_properties("${PRE_COMPILE_CPP}" 
            PROPERTIES COMPILE_FLAGS "/YcStdAfx.h"
            )
    endif()

    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE FALSE
        )
endif()
