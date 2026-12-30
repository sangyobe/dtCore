set(CORE_SRCS "")
set(CORE_HDRS "")

if(BUILD_dtCore)
    file(GLOB_RECURSE CORE_SRCS "./thread/*.cpp" "./utils/*.cpp" "./log/*.cpp")
    file(GLOB_RECURSE CORE_HDRS 
        "${CMAKE_SOURCE_DIR}/include/dtCore/*.h" 
        "${CMAKE_SOURCE_DIR}/include/dtCore/*.ipp"
        "${CMAKE_SOURCE_DIR}/include/dtCore/*.hpp"
    )

    if(CORE_SRCS)
        add_library(dtcore STATIC
            ${CORE_SRCS}
            ${CORE_HDRS})
        target_include_directories(dtcore PUBLIC
            ${CMAKE_SOURCE_DIR}/include
        )
        target_link_libraries(dtcore PUBLIC 
            spdlog::spdlog
        )

        # generate pkg-config.pc
        set(pc_target dtcore)
        set(pc_name dtCore library)
        set(pc_desc "${CMAKE_PROJECT_DESCRIPTION}")
        set(pc_url "${CMAKE_PROJECT_HOMEPAGE_URL}") 
        set(pc_version "${CMAKE_PROJECT_VERSION}") 
        configure_file(${CMAKE_SOURCE_DIR}/cmake/package.pc.in "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc" @ONLY)

        # install
        install(TARGETS dtcore
                INCLUDES DESTINATION ${CMAKE_INSTALL_PREFIX}/include
                RUNTIME  DESTINATION ${CMAKE_INSTALL_PREFIX}/bin
                LIBRARY  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
                ARCHIVE  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
        )
        install(FILES                "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc"
                DESTINATION          "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig/"
        )
    endif()
endif()

if(BUILD_dtProto AND BUILD_dtProto_gRPC AND BUILD_dtCore_gRPC)
    if(NOT TARGET dtcore)
        message(FATAL_ERROR "BUILD_dtCore_gRPC requires BUILD_dtCore to be ON")
    endif()

    file(GLOB_RECURSE GRPC_SRCS "./daq/grpc/*.cpp")
    file(GLOB_RECURSE GRPC_HDRS
        "${CMAKE_SOURCE_DIR}/include/dtCore/src/dtDAQ/grpc/*.h"
        "${CMAKE_SOURCE_DIR}/include/dtCore/src/dtDAQ/grpc/*.hpp"
    )

    if(GRPC_SRCS)
        add_library(dtcore_grpc STATIC
            ${GRPC_SRCS}
            ${GRPC_HDRS})
        target_include_directories(dtcore_grpc PUBLIC
            ${Protobuf_INCLUDE_DIRS}
            ${CMAKE_CURRENT_BINARY_DIR}
        )
        target_link_libraries(dtcore_grpc PUBLIC
            dtcore
            ${_PROTOBUF_LIBPROTOBUF}
            ${_GRPC_GRPCPP}
            ${_GRPC_REFLECTION}
        )

        # generate pkg-config.pc
        set(pc_target dtcore_grpc)
        set(pc_name dtCore gRPC service binding)
        set(pc_desc "${CMAKE_PROJECT_DESCRIPTION}")
        set(pc_url "${CMAKE_PROJECT_HOMEPAGE_URL}") 
        set(pc_version "${CMAKE_PROJECT_VERSION}") 
        configure_file(${CMAKE_SOURCE_DIR}/cmake/package.pc.in "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc" @ONLY)

        # install
        install(TARGETS dtcore_grpc
                INCLUDES DESTINATION ${CMAKE_INSTALL_PREFIX}/include
                RUNTIME  DESTINATION ${CMAKE_INSTALL_PREFIX}/bin
                LIBRARY  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
                ARCHIVE  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
        )
        install(FILES                "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc"
                DESTINATION          "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig/"
        )
    endif()

endif()

if(BUILD_dtCore_EtherCAT)
    if(NOT TARGET dtcore)
        message(FATAL_ERROR "BUILD_dtCore_EtherCAT requires BUILD_dtCore to be ON")
    endif()

    # Link against the RTDM (native Xenomai driver) variant of the IgH EtherCAT
    # master library, not the plain userspace "ethercat" library, so that
    # cyclic PDO exchange keeps its real-time guarantees.
    find_path(ECRT_INCLUDE_DIR ecrt.h HINTS /opt/etherlab/include)
    find_library(ECRT_LIBRARY NAMES ethercat_rtdm HINTS /opt/etherlab/lib)
    if(NOT ECRT_INCLUDE_DIR OR NOT ECRT_LIBRARY)
        message(FATAL_ERROR "BUILD_dtCore_EtherCAT=ON but ecrt.h/libethercat_rtdm could not be found. "
                             "Install the IgH EtherCAT master (EtherLab, RTDM/Xenomai variant) or disable BUILD_dtCore_EtherCAT.")
    endif()
    message(STATUS "Using EtherCAT (IgH EtherLab, RTDM native driver)")
    message(STATUS "    ECRT_INCLUDE_DIR ${ECRT_INCLUDE_DIR}")
    message(STATUS "    ECRT_LIBRARY ${ECRT_LIBRARY}")

    file(GLOB ETHERCAT_SRCS "./ethercat/*.cpp")
    file(GLOB_RECURSE ETHERCAT_HDRS
        "${CMAKE_SOURCE_DIR}/include/dtCore/src/dtEtherCAT/*.h"
        "${CMAKE_SOURCE_DIR}/include/dtCore/src/dtEtherCAT/*.hpp"
    )

    if(ETHERCAT_SRCS)
        add_library(dtcore_ethercat STATIC
            ${ETHERCAT_SRCS}
            ${ETHERCAT_HDRS})
        target_include_directories(dtcore_ethercat PUBLIC
            ${CMAKE_SOURCE_DIR}/include
            ${ECRT_INCLUDE_DIR}
        )
        target_link_libraries(dtcore_ethercat PUBLIC
            dtcore
            ${ECRT_LIBRARY}
        )

        # generate pkg-config.pc
        set(pc_target dtcore_ethercat)
        set(pc_name dtCore EtherCAT (IgH EtherLab) binding)
        set(pc_desc "${CMAKE_PROJECT_DESCRIPTION}")
        set(pc_url "${CMAKE_PROJECT_HOMEPAGE_URL}")
        set(pc_version "${CMAKE_PROJECT_VERSION}")
        configure_file(${CMAKE_SOURCE_DIR}/cmake/package.pc.in "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc" @ONLY)

        # install
        install(TARGETS dtcore_ethercat
                INCLUDES DESTINATION ${CMAKE_INSTALL_PREFIX}/include
                RUNTIME  DESTINATION ${CMAKE_INSTALL_PREFIX}/bin
                LIBRARY  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
                ARCHIVE  DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
        )
        install(FILES                "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/pkgconfig/${pc_target}.pc"
                DESTINATION          "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig/"
        )
    endif()
endif()