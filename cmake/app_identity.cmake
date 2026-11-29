# The identity of an app build, in one place: the package's TITLE, TITLE_ID and CONTENT_ID, the package's file name, and
# the folder the app keeps its data in.
#
# cmake/ps4_pkg.cmake writes these into param.sfo, pkg.gp4 and the .pkg's name, and the app itself answers with them
# (src/core/version.cpp, through the header generated from this file), so a package can never describe an app other than
# the one inside it.
#
# Inputs: PLAYTUBE_DEV, PLAYTUBE_KIDS (the build's options). Neither: the release app.
# Outputs, in the caller's scope: PLAYTUBE_APP_TITLE, PLAYTUBE_APP_FOLDER, PLAYTUBE_APP_TITLE_ID,
# PLAYTUBE_APP_CONTENT_ID, PLAYTUBE_APP_PKG.
function(playtube_app_identity)
    if(PLAYTUBE_DEV AND PLAYTUBE_KIDS)
        message(FATAL_ERROR "PLAYTUBE_DEV and PLAYTUBE_KIDS are two different apps: build one or the other")
    endif()
    if(PLAYTUBE_DEV)
        set(title "Playtube Dev")
        set(folder "PlaytubeDev")
        set(title_id "PLTB00001")
    elseif(PLAYTUBE_KIDS)
        set(title "Playtube Kids")
        set(folder "PlaytubeKids")
        set(title_id "PLTB00002")
    else()
        set(title "Playtube")
        set(folder "Playtube")
        set(title_id "PLTB00000")
    endif()
    # a PS4 title id is four letters and five digits (param.sfo's TITLE_ID holds 12 bytes at most); the classes are
    # spelled out because CMake's regular expressions have no {n} repetition
    if(NOT title_id MATCHES "^[A-Z][A-Z][A-Z][A-Z][0-9][0-9][0-9][0-9][0-9]$")
        message(FATAL_ERROR "the title id \"${title_id}\" is not four letters and five digits")
    endif()
    if(title STREQUAL "" OR folder STREQUAL "")
        message(FATAL_ERROR "the app's title (\"${title}\") and data folder (\"${folder}\") must both be set")
    endif()
    # IV0001-<title id>_00-<title id>0100000: param.sfo's CONTENT_ID is 36 characters for this scheme
    set(content_id "IV0001-${title_id}_00-${title_id}0100000")
    if(NOT content_id MATCHES
       "^IV0001-[A-Z][A-Z][A-Z][A-Z][0-9][0-9][0-9][0-9][0-9]_00-[A-Z][A-Z][A-Z][A-Z][0-9][0-9][0-9][0-9][0-9]0100000$")
        message(FATAL_ERROR "the content id \"${content_id}\" does not follow IV0001-XXXXXXXX_00-XXXXXXXX0100000")
    endif()
    set(PLAYTUBE_APP_TITLE "${title}" PARENT_SCOPE)
    set(PLAYTUBE_APP_FOLDER "${folder}" PARENT_SCOPE)
    set(PLAYTUBE_APP_TITLE_ID "${title_id}" PARENT_SCOPE)
    set(PLAYTUBE_APP_CONTENT_ID "${content_id}" PARENT_SCOPE)
    set(PLAYTUBE_APP_PKG "${content_id}.pkg" PARENT_SCOPE)
endfunction()
