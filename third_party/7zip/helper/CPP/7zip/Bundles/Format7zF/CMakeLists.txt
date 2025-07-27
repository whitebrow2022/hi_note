cmake_minimum_required(VERSION 3.27)

project(Format7zF)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_definitions(-DZ7_EXTERNAL_CODECS)
#add_definitions(-DZ7_LZMA_DEC_OPT)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/Common")
set(WIN_SRC_DIR "${ZIP_GROUP_DIR}/CPP/Windows")
set(SEVEN_7ZIP_COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Common")
set(AR_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive")
set(AR_COMMON_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Common")
set(SEVEN_Z_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/7z")
set(CAB_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Cab")
set(CHM_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Chm")
set(ISO_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Iso")
set(NSIS_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Nsis")
set(RAR_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Rar")
set(TAR_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Tar")
set(UDF_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Udf")
set(WIM_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Wim")
set(ZIP_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Zip")
set(COMPRESS_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Compress")
set(CRYPTO_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Crypto")
set(C_SRC_DIR "${ZIP_GROUP_DIR}/C")
set(RES_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Bundles/Format7zF")
set(PRECOMPILE_SRC_DIR "${ZIP_GROUP_DIR}/CPP/7zip/Bundles/Format7zF")
set(SEVEN_ZIP_DEF_FILE "${ZIP_GROUP_DIR}/CPP/7zip/Archive/Archive2.def")

set(COMMON_SRC 
    ${COMMON_SRC_DIR}/CRC.cpp
    ${COMMON_SRC_DIR}/CrcReg.cpp
    ${COMMON_SRC_DIR}/DynLimBuf.cpp
    ${COMMON_SRC_DIR}/IntToString.cpp
    ${COMMON_SRC_DIR}/LzFindPrepare.cpp
    ${COMMON_SRC_DIR}/Md5Reg.cpp
    ${COMMON_SRC_DIR}/MyMap.cpp
    ${COMMON_SRC_DIR}/MyString.cpp
    ${COMMON_SRC_DIR}/MyVector.cpp
    ${COMMON_SRC_DIR}/MyXml.cpp
    ${COMMON_SRC_DIR}/NewHandler.cpp
    ${COMMON_SRC_DIR}/Sha1Reg.cpp
    ${COMMON_SRC_DIR}/Sha256Reg.cpp
    ${COMMON_SRC_DIR}/Sha3Reg.cpp
    ${COMMON_SRC_DIR}/Sha512Reg.cpp
    ${COMMON_SRC_DIR}/Sha512Prepare.cpp
    ${COMMON_SRC_DIR}/StringConvert.cpp
    ${COMMON_SRC_DIR}/StringToInt.cpp
    ${COMMON_SRC_DIR}/UTFConvert.cpp
    ${COMMON_SRC_DIR}/Wildcard.cpp
    ${COMMON_SRC_DIR}/Xxh64Reg.cpp
    ${COMMON_SRC_DIR}/XzCrc64Init.cpp
    ${COMMON_SRC_DIR}/XzCrc64Reg.cpp
	${COMMON_SRC_DIR}/Sha1Prepare.cpp
	${COMMON_SRC_DIR}/Sha256Prepare.cpp
    )
if(NOT WIN32)
    list(APPEND COMMON_SRC "${COMMON_SRC_DIR}/MyWindows.cpp")
endif()

set(WIN_SRC
    ${WIN_SRC_DIR}/FileDir.cpp
    ${WIN_SRC_DIR}/FileFind.cpp
    ${WIN_SRC_DIR}/FileIO.cpp
    ${WIN_SRC_DIR}/FileName.cpp
    ${WIN_SRC_DIR}/PropVariant.cpp
    ${WIN_SRC_DIR}/PropVariantConv.cpp
    ${WIN_SRC_DIR}/PropVariantUtils.cpp
    ${WIN_SRC_DIR}/Synchronization.cpp
    ${WIN_SRC_DIR}/System.cpp
    ${WIN_SRC_DIR}/TimeUtils.cpp
    )

set(SEVEN_7ZIP_COMMON_SRC
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/CreateCoder.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/CWrappers.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/InBuffer.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/InOutTempBuffer.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/FilterCoder.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/LimitedStreams.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/LockedStream.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/MemBlocks.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/MethodId.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/MethodProps.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/OffsetStream.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/OutBuffer.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/OutMemStream.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/ProgressMt.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/ProgressUtils.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/PropId.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/StreamBinder.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/StreamObjects.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/StreamUtils.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/UniqBlocks.cpp
    ${SEVEN_7ZIP_COMMON_SRC_DIR}/VirtThread.cpp
    )

set(AR_SRC
    ${AR_SRC_DIR}/ApfsHandler.cpp
    ${AR_SRC_DIR}/ApmHandler.cpp
    ${AR_SRC_DIR}/ArHandler.cpp
    ${AR_SRC_DIR}/ArjHandler.cpp
    ${AR_SRC_DIR}/Base64Handler.cpp
    ${AR_SRC_DIR}/Bz2Handler.cpp
    ${AR_SRC_DIR}/ComHandler.cpp
    ${AR_SRC_DIR}/CpioHandler.cpp
    ${AR_SRC_DIR}/CramfsHandler.cpp
    ${AR_SRC_DIR}/DeflateProps.cpp
    ${AR_SRC_DIR}/DmgHandler.cpp
    ${AR_SRC_DIR}/ElfHandler.cpp
    ${AR_SRC_DIR}/ExtHandler.cpp
    ${AR_SRC_DIR}/FatHandler.cpp
    ${AR_SRC_DIR}/FlvHandler.cpp
    ${AR_SRC_DIR}/GzHandler.cpp
    ${AR_SRC_DIR}/GptHandler.cpp
    ${AR_SRC_DIR}/HandlerCont.cpp
    ${AR_SRC_DIR}/HfsHandler.cpp
    ${AR_SRC_DIR}/IhexHandler.cpp
    ${AR_SRC_DIR}/LpHandler.cpp
    ${AR_SRC_DIR}/LzhHandler.cpp
    ${AR_SRC_DIR}/LzmaHandler.cpp
    ${AR_SRC_DIR}/MachoHandler.cpp
    ${AR_SRC_DIR}/MbrHandler.cpp
    ${AR_SRC_DIR}/MslzHandler.cpp
    ${AR_SRC_DIR}/MubHandler.cpp
    ${AR_SRC_DIR}/NtfsHandler.cpp
    ${AR_SRC_DIR}/PeHandler.cpp
    ${AR_SRC_DIR}/PpmdHandler.cpp
    ${AR_SRC_DIR}/QcowHandler.cpp
    ${AR_SRC_DIR}/RpmHandler.cpp
    ${AR_SRC_DIR}/SparseHandler.cpp
    ${AR_SRC_DIR}/SplitHandler.cpp
    ${AR_SRC_DIR}/SquashfsHandler.cpp
    ${AR_SRC_DIR}/SwfHandler.cpp
    ${AR_SRC_DIR}/UefiHandler.cpp
    ${AR_SRC_DIR}/VdiHandler.cpp
    ${AR_SRC_DIR}/VhdHandler.cpp
    ${AR_SRC_DIR}/VhdxHandler.cpp
    ${AR_SRC_DIR}/VmdkHandler.cpp
    ${AR_SRC_DIR}/XarHandler.cpp
    ${AR_SRC_DIR}/XzHandler.cpp
    ${AR_SRC_DIR}/ZHandler.cpp
    ${AR_SRC_DIR}/ZstdHandler.cpp
	${AR_SRC_DIR}/ArchiveExports.cpp
	${AR_SRC_DIR}/DllExports2.cpp
    )

set(AR_COMMON_SRC
    ${AR_COMMON_SRC_DIR}/CoderMixer2.cpp
    ${AR_COMMON_SRC_DIR}/DummyOutStream.cpp
    ${AR_COMMON_SRC_DIR}/FindSignature.cpp
    ${AR_COMMON_SRC_DIR}/InStreamWithCRC.cpp
    ${AR_COMMON_SRC_DIR}/ItemNameUtils.cpp
    ${AR_COMMON_SRC_DIR}/MultiStream.cpp
    ${AR_COMMON_SRC_DIR}/OutStreamWithCRC.cpp
    ${AR_COMMON_SRC_DIR}/OutStreamWithSha1.cpp
    ${AR_COMMON_SRC_DIR}/HandlerOut.cpp
    ${AR_COMMON_SRC_DIR}/ParseProperties.cpp
    ${AR_COMMON_SRC_DIR}/ItemNameUtils.cpp
    )
	
set(SEVEN_Z_SRC
    ${SEVEN_Z_SRC_DIR}/7zCompressionMode.cpp
    ${SEVEN_Z_SRC_DIR}/7zDecode.cpp
    ${SEVEN_Z_SRC_DIR}/7zEncode.cpp
    ${SEVEN_Z_SRC_DIR}/7zExtract.cpp
    ${SEVEN_Z_SRC_DIR}/7zFolderInStream.cpp
    ${SEVEN_Z_SRC_DIR}/7zHandler.cpp
    ${SEVEN_Z_SRC_DIR}/7zHandlerOut.cpp
    ${SEVEN_Z_SRC_DIR}/7zHeader.cpp
    ${SEVEN_Z_SRC_DIR}/7zIn.cpp
    ${SEVEN_Z_SRC_DIR}/7zOut.cpp
    ${SEVEN_Z_SRC_DIR}/7zProperties.cpp
    ${SEVEN_Z_SRC_DIR}/7zSpecStream.cpp
    ${SEVEN_Z_SRC_DIR}/7zUpdate.cpp
    ${SEVEN_Z_SRC_DIR}/7zRegister.cpp
    )
	
set(CAB_SRC
    ${CAB_SRC_DIR}/CabBlockInStream.cpp
    ${CAB_SRC_DIR}/CabHandler.cpp
    ${CAB_SRC_DIR}/CabHeader.cpp
    ${CAB_SRC_DIR}/CabIn.cpp
    ${CAB_SRC_DIR}/CabRegister.cpp
    )

set(CHM_SRC
    ${CHM_SRC_DIR}/ChmHandler.cpp
    ${CHM_SRC_DIR}/ChmIn.cpp
    )

set(ISO_SRC
    ${ISO_SRC_DIR}/IsoHandler.cpp
    ${ISO_SRC_DIR}/IsoHeader.cpp
    ${ISO_SRC_DIR}/IsoIn.cpp
    ${ISO_SRC_DIR}/IsoRegister.cpp
    )
	
set(NSIS_SRC
    ${NSIS_SRC_DIR}/NsisDecode.cpp
    ${NSIS_SRC_DIR}/NsisHandler.cpp
    ${NSIS_SRC_DIR}/NsisIn.cpp
    ${NSIS_SRC_DIR}/NsisRegister.cpp
    )
	
set(RAR_SRC
    ${RAR_SRC_DIR}/RarHandler.cpp
    ${RAR_SRC_DIR}/Rar5Handler.cpp
    )
	
set(TAR_SRC
    ${TAR_SRC_DIR}/TarHandler.cpp
    ${TAR_SRC_DIR}/TarHandlerOut.cpp
    ${TAR_SRC_DIR}/TarHeader.cpp
    ${TAR_SRC_DIR}/TarIn.cpp
    ${TAR_SRC_DIR}/TarOut.cpp
    ${TAR_SRC_DIR}/TarUpdate.cpp
    ${TAR_SRC_DIR}/TarRegister.cpp
    )
	
set(UDF_SRC
    ${UDF_SRC_DIR}/UdfHandler.cpp
    ${UDF_SRC_DIR}/UdfIn.cpp
    )
	
set(WIM_SRC
    ${WIM_SRC_DIR}/WimHandler.cpp
    ${WIM_SRC_DIR}/WimHandlerOut.cpp
    ${WIM_SRC_DIR}/WimIn.cpp
    ${WIM_SRC_DIR}/WimRegister.cpp
    )
	
set(ZIP_SRC
    ${ZIP_SRC_DIR}/ZipAddCommon.cpp
    ${ZIP_SRC_DIR}/ZipHandler.cpp
    ${ZIP_SRC_DIR}/ZipHandlerOut.cpp
    ${ZIP_SRC_DIR}/ZipIn.cpp
    ${ZIP_SRC_DIR}/ZipItem.cpp
    ${ZIP_SRC_DIR}/ZipOut.cpp
    ${ZIP_SRC_DIR}/ZipUpdate.cpp
    ${ZIP_SRC_DIR}/ZipRegister.cpp
    )

set(COMPRESS_SRC
    ${COMPRESS_SRC_DIR}/Bcj2Coder.cpp
    ${COMPRESS_SRC_DIR}/Bcj2Register.cpp
    ${COMPRESS_SRC_DIR}/BcjCoder.cpp
    ${COMPRESS_SRC_DIR}/BcjRegister.cpp
    ${COMPRESS_SRC_DIR}/BitlDecoder.cpp
    ${COMPRESS_SRC_DIR}/BranchMisc.cpp
    ${COMPRESS_SRC_DIR}/BranchRegister.cpp
    ${COMPRESS_SRC_DIR}/ByteSwap.cpp
    ${COMPRESS_SRC_DIR}/BZip2Crc.cpp
    ${COMPRESS_SRC_DIR}/BZip2Decoder.cpp
    ${COMPRESS_SRC_DIR}/BZip2Encoder.cpp
    ${COMPRESS_SRC_DIR}/BZip2Register.cpp
    ${COMPRESS_SRC_DIR}/CopyCoder.cpp
    ${COMPRESS_SRC_DIR}/CopyRegister.cpp
    ${COMPRESS_SRC_DIR}/Deflate64Register.cpp
    ${COMPRESS_SRC_DIR}/DeflateDecoder.cpp
    ${COMPRESS_SRC_DIR}/DeflateEncoder.cpp
    ${COMPRESS_SRC_DIR}/DeflateRegister.cpp
    ${COMPRESS_SRC_DIR}/DeltaFilter.cpp
    ${COMPRESS_SRC_DIR}/ImplodeDecoder.cpp
    ${COMPRESS_SRC_DIR}/LzfseDecoder.cpp
    ${COMPRESS_SRC_DIR}/LzhDecoder.cpp
    ${COMPRESS_SRC_DIR}/Lzma2Decoder.cpp
    ${COMPRESS_SRC_DIR}/Lzma2Encoder.cpp
    ${COMPRESS_SRC_DIR}/Lzma2Register.cpp
    ${COMPRESS_SRC_DIR}/LzmaDecoder.cpp
    ${COMPRESS_SRC_DIR}/LzmaEncoder.cpp
    ${COMPRESS_SRC_DIR}/LzmaRegister.cpp
    ${COMPRESS_SRC_DIR}/LzmsDecoder.cpp
    ${COMPRESS_SRC_DIR}/LzOutWindow.cpp
    ${COMPRESS_SRC_DIR}/LzxDecoder.cpp
    ${COMPRESS_SRC_DIR}/PpmdDecoder.cpp
    ${COMPRESS_SRC_DIR}/PpmdEncoder.cpp
    ${COMPRESS_SRC_DIR}/PpmdRegister.cpp
    ${COMPRESS_SRC_DIR}/PpmdZip.cpp
    ${COMPRESS_SRC_DIR}/QuantumDecoder.cpp
    ${COMPRESS_SRC_DIR}/Rar1Decoder.cpp
    ${COMPRESS_SRC_DIR}/Rar2Decoder.cpp
    ${COMPRESS_SRC_DIR}/Rar3Decoder.cpp
    ${COMPRESS_SRC_DIR}/Rar3Vm.cpp
    ${COMPRESS_SRC_DIR}/Rar5Decoder.cpp
    ${COMPRESS_SRC_DIR}/RarCodecsRegister.cpp
    ${COMPRESS_SRC_DIR}/ShrinkDecoder.cpp
    ${COMPRESS_SRC_DIR}/XpressDecoder.cpp
    ${COMPRESS_SRC_DIR}/XzDecoder.cpp
    ${COMPRESS_SRC_DIR}/XzEncoder.cpp
    ${COMPRESS_SRC_DIR}/ZlibDecoder.cpp
    ${COMPRESS_SRC_DIR}/ZlibEncoder.cpp
    ${COMPRESS_SRC_DIR}/ZDecoder.cpp
    ${COMPRESS_SRC_DIR}/ZstdDecoder.cpp
	${COMPRESS_SRC_DIR}/CodecExports.cpp
    )
	
set(CRYPTO_SRC
    ${CRYPTO_SRC_DIR}/7zAes.cpp
    ${CRYPTO_SRC_DIR}/7zAesRegister.cpp
    ${CRYPTO_SRC_DIR}/HmacSha1.cpp
    ${CRYPTO_SRC_DIR}/HmacSha256.cpp
    ${CRYPTO_SRC_DIR}/MyAes.cpp
    ${CRYPTO_SRC_DIR}/MyAesReg.cpp
    ${CRYPTO_SRC_DIR}/Pbkdf2HmacSha1.cpp
    ${CRYPTO_SRC_DIR}/RandGen.cpp
    ${CRYPTO_SRC_DIR}/Rar20Crypto.cpp
    ${CRYPTO_SRC_DIR}/Rar5Aes.cpp
    ${CRYPTO_SRC_DIR}/RarAes.cpp
    ${CRYPTO_SRC_DIR}/WzAes.cpp
    ${CRYPTO_SRC_DIR}/ZipCrypto.cpp
    ${CRYPTO_SRC_DIR}/ZipStrong.cpp
    )

set(C_SRC
    ${C_SRC_DIR}/7zBuf2.c
    ${C_SRC_DIR}/7zStream.c
    ${C_SRC_DIR}/Alloc.c
    ${C_SRC_DIR}/Bcj2.c
    ${C_SRC_DIR}/Bcj2Enc.c
    ${C_SRC_DIR}/Blake2s.c
    ${C_SRC_DIR}/Bra.c
    ${C_SRC_DIR}/Bra86.c
    ${C_SRC_DIR}/BraIA64.c
    ${C_SRC_DIR}/BwtSort.c
    ${C_SRC_DIR}/CpuArch.c
    ${C_SRC_DIR}/Delta.c
    ${C_SRC_DIR}/HuffEnc.c
    ${C_SRC_DIR}/LzFind.c
    ${C_SRC_DIR}/LzFindMt.c
    ${C_SRC_DIR}/Lzma2Dec.c
    ${C_SRC_DIR}/Lzma2DecMt.c
    ${C_SRC_DIR}/Lzma2Enc.c
    ${C_SRC_DIR}/LzmaDec.c
    ${C_SRC_DIR}/LzmaEnc.c
    ${C_SRC_DIR}/Md5.c
    ${C_SRC_DIR}/MtCoder.c
    ${C_SRC_DIR}/MtDec.c
    ${C_SRC_DIR}/Ppmd7.c
    ${C_SRC_DIR}/Ppmd7Dec.c
    ${C_SRC_DIR}/Ppmd7aDec.c
    ${C_SRC_DIR}/Ppmd7Enc.c
    ${C_SRC_DIR}/Ppmd8.c
    ${C_SRC_DIR}/Ppmd8Dec.c
    ${C_SRC_DIR}/Ppmd8Enc.c
    ${C_SRC_DIR}/Sha3.c
    ${C_SRC_DIR}/Sha512.c
    ${C_SRC_DIR}/Sha512Opt.c
    ${C_SRC_DIR}/Sort.c
    ${C_SRC_DIR}/SwapBytes.c
    ${C_SRC_DIR}/Threads.c
    ${C_SRC_DIR}/Xxh64.c
    ${C_SRC_DIR}/Xz.c
    ${C_SRC_DIR}/XzDec.c
    ${C_SRC_DIR}/XzEnc.c
    ${C_SRC_DIR}/XzIn.c
    ${C_SRC_DIR}/ZstdDec.c
	${C_SRC_DIR}/Aes.c
	${C_SRC_DIR}/AesOpt.c
	${C_SRC_DIR}/7zCrc.c
	${C_SRC_DIR}/7zCrcOpt.c
	${C_SRC_DIR}/XzCrc64.c
	${C_SRC_DIR}/XzCrc64Opt.c
	${C_SRC_DIR}/LzFindOpt.c
	${C_SRC_DIR}/Sha1.c
	${C_SRC_DIR}/Sha1Opt.c
	${C_SRC_DIR}/Sha256.c
	${C_SRC_DIR}/Sha256Opt.c
    )

set(SEVEN_7ZIP_SRC 
   ${COMMON_SRC}
   ${WIN_SRC}
   ${SEVEN_7ZIP_COMMON_SRC}
   ${AR_COMMON_SRC}
   ${AR_SRC}
   ${SEVEN_Z_SRC}
   ${CAB_SRC}
   ${CHM_SRC}
   ${ISO_SRC}
   ${NSIS_SRC}
   ${RAR_SRC}
   ${TAR_SRC}
   ${UDF_SRC}
   ${WIM_SRC}
   ${ZIP_SRC}
   ${COMPRESS_SRC}
   ${CRYPTO_SRC}
   ${C_SRC}
   "${PRECOMPILE_SRC_DIR}/StdAfx.cpp"
   )

source_group(TREE ${ZIP_GROUP_DIR} PREFIX "7zip" FILES ${SEVEN_7ZIP_SRC})

set(RES_SRC
    ${RES_SRC_DIR}/resource.rc
    )
source_group(TREE ${ZIP_GROUP_DIR} PREFIX "resource" FILES ${RES_SRC})

source_group(TREE ${ZIP_GROUP_DIR} PREFIX "def" FILES ${SEVEN_ZIP_DEF_FILE})


if(WIN32 AND USE_PRE_COMPILE)
    set(PRE_COMPILE_H "${PRECOMPILE_SRC_DIR}/StdAfx.h")
    set(PRE_COMPILE_CPP "${PRECOMPILE_SRC_DIR}/StdAfx.cpp")
    set(PRE_COMPILE_SRC
        ${PRE_COMPILE_H}
        ${PRE_COMPILE_CPP}
        )
    source_group(TREE ${ZIP_GROUP_DIR} PREFIX "PreCompile" FILES ${PRE_COMPILE_SRC})
    list(APPEND ZIP_SRC ${SEVEN_7ZIP_SRC})
endif()
add_library(${PROJECT_NAME} SHARED ${SEVEN_7ZIP_SRC} ${RES_SRC} ${SEVEN_ZIP_DEF_FILE})

if(WIN32)
    if (USE_PRE_COMPILE AND EXISTS "${PRE_COMPILE_H}" AND EXISTS "${PRE_COMPILE_CPP}")
        foreach(SEVEN_7ZIP_SRC_FILE_PATH ${SEVEN_7ZIP_SRC})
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
	
	set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "/DEF:${DEF_FILE_PATH}")

    set(ZIP_OUTPUT_NAME "7z")
    set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${ZIP_OUTPUT_NAME}")
    set(ZIP_PDB_OUTPUT_NAME "${PROJECT_NAME}")
    set_target_properties(${PROJECT_NAME} PROPERTIES COMPILE_PDB_NAME "${ZIP_PDB_OUTPUT_NAME}")
endif()

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION C
        XCODE_ATTRIBUTE_INSTALL_PATH @executable_path/../Frameworks
        )
endif()
