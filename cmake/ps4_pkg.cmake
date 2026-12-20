# PS4 packaging with the OpenOrbis tools: ELF -> eboot.bin (create-fself) -> param.sfo -> pkg.gp4 -> pkg.
# Shipped from the toolchain samples: sce_sys/about/right.sprx and sce_module/{libc,libSceFios2}.prx.
#
# Everything that identifies the app in the package (param.sfo's TITLE, TITLE_ID and CONTENT_ID, the pkg's file name)
# comes from cmake/app_identity.cmake: the same values the app answers with, so no build can package the release app's
# identity beside it. Nothing here spells a title id or a name out.
include("${CMAKE_CURRENT_LIST_DIR}/app_identity.cmake")
function(playtube_add_ps4_pkg target)
    set(tools "$ENV{OPENORBIS}/bin/linux")
    set(samples "$ENV{OPENORBIS}/samples/piglet")
    set(stage "${CMAKE_BINARY_DIR}/pkg")
    # the build's identity, from the build's options alone (cmake/app_identity.cmake)
    playtube_app_identity()
    set(auth_info "000000000000000000000000001C004000FF000000000080000000000000000000000000000000000000008000400040000000000000008000000000000000080040FFFF000000F000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000")
    # param.sfo versions are "XX.YY"
    set(major "0${PROJECT_VERSION_MAJOR}")
    set(minor "0${PROJECT_VERSION_MINOR}")
    string(LENGTH "${major}" length)
    math(EXPR start "${length} - 2")
    string(SUBSTRING "${major}" ${start} 2 major)
    string(LENGTH "${minor}" length)
    math(EXPR start "${length} - 2")
    string(SUBSTRING "${minor}" ${start} 2 minor)
    set(version "${major}.${minor}")
    # the home screen's icon: the kids app shows YouTube Kids' (resources/ps4/kids), the others Playtube's; pic1 (the
    # picture the console draws behind the selected app) stays Playtube's background for every build
    set(icon "${CMAKE_SOURCE_DIR}/resources/ps4/sce_sys/icon0.png")
    if(PLAYTUBE_KIDS)
        set(icon "${CMAKE_SOURCE_DIR}/resources/ps4/kids/sce_sys/icon0.png")
    endif()
    set(picture "${CMAKE_SOURCE_DIR}/resources/ps4/sce_sys/pic1.png")
    set(sfo "${stage}/sce_sys/param.sfo")
    set(pkg "${stage}/${PLAYTUBE_APP_PKG}")
    set(files
        eboot.bin
        sce_sys/param.sfo
        sce_sys/icon0.png
        sce_sys/pic1.png
        sce_sys/about/right.sprx
        sce_module/libc.prx
        sce_module/libSceFios2.prx
    )
    file(GLOB_RECURSE resource_files RELATIVE ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/resources/fonts/* ${CMAKE_SOURCE_DIR}/resources/i18n/* ${CMAKE_SOURCE_DIR}/resources/certs/*
        ${CMAKE_SOURCE_DIR}/resources/licenses/*)
    list(APPEND files ${resource_files} resources/THIRD_PARTY_LICENSES resources/CHANGELOG.md)
    string(REPLACE ";" " " files_arg "${files}")
    file(MAKE_DIRECTORY "${stage}")

    add_custom_command(OUTPUT "${pkg}"
        COMMAND ${CMAKE_COMMAND} -E rm -rf sce_sys sce_module resources eboot.bin pkg.gp4 "${pkg}"
        COMMAND ${CMAKE_COMMAND} -E make_directory sce_sys/about sce_module resources resources/licenses
        # program authority id and capabilities: the toolchain's defaults for homebrew apps. Without the auth info
        # the app may not map the system flexible memory that the C library's heap (musl, 2600 MiB) is built on:
        # the first malloc crashed on the console (CE-34878-0)
        COMMAND "${tools}/create-fself" "-in=$<TARGET_FILE:${target}>" "-out=${CMAKE_BINARY_DIR}/${target}.oelf"
            --eboot "eboot.bin" --paid 0x3800000000000035 --authinfo "${auth_info}"
        COMMAND ${CMAKE_COMMAND} -E copy "${icon}" sce_sys/icon0.png
        COMMAND ${CMAKE_COMMAND} -E copy "${picture}" sce_sys/pic1.png
        COMMAND ${CMAKE_COMMAND} -E copy "${samples}/sce_sys/about/right.sprx" sce_sys/about/right.sprx
        COMMAND ${CMAKE_COMMAND} -E copy "${samples}/sce_module/libc.prx" "${samples}/sce_module/libSceFios2.prx" sce_module/
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/resources/fonts" resources/fonts
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/resources/certs" resources/certs
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/resources/i18n" resources/i18n
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/resources/licenses" resources/licenses
        COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_SOURCE_DIR}/THIRD_PARTY_LICENSES" resources/
        COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_SOURCE_DIR}/CHANGELOG.md" resources/
        COMMAND "${tools}/PkgTool.Core" sfo_new "${sfo}"
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" APP_TYPE --type Integer --maxsize 4 --value 1
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" APP_VER --type Utf8 --maxsize 8 --value "${version}"
        # 0x2: system dialogs follow the console "Enter button" setting
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" ATTRIBUTE --type Integer --maxsize 4 --value 2
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" CATEGORY --type Utf8 --maxsize 4 --value gde
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" CONTENT_ID --type Utf8 --maxsize 48 --value "${PLAYTUBE_APP_CONTENT_ID}"
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" FORMAT --type Utf8 --maxsize 4 --value obs
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" SYSTEM_VER --type Integer --maxsize 4 --value 1020
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" TITLE --type Utf8 --maxsize 128 --value "${PLAYTUBE_APP_TITLE}"
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" TITLE_ID --type Utf8 --maxsize 12 --value "${PLAYTUBE_APP_TITLE_ID}"
        COMMAND "${tools}/PkgTool.Core" sfo_setentry "${sfo}" VERSION --type Utf8 --maxsize 8 --value "${version}"
        COMMAND "${tools}/create-gp4" -out pkg.gp4 "--content-id=${PLAYTUBE_APP_CONTENT_ID}" --files "${files_arg}"
        COMMAND "${tools}/PkgTool.Core" pkg_build pkg.gp4 .
        WORKING_DIRECTORY "${stage}"
        DEPENDS ${target} "${icon}" "${picture}"
        VERBATIM)
    add_custom_target(${target}_pkg ALL DEPENDS "${pkg}")
endfunction()
