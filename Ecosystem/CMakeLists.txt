set(ECOSYSTEM_SOURCES
    main.cpp
    src/Animal.cpp
    src/Carnivore.cpp
    src/Config.cpp
    src/Entity.cpp
    src/Herbivore.cpp
    src/Plant.cpp
    src/World.cpp
)

set(ECOSYSTEM_HEADERS
    include/Animal.h
    include/Carnivore.h
    include/Cell.h
    include/Config.h
    include/Entity.h
    include/Herbivore.h
    include/Plant.h
    include/World.h
)

set(ECOSYSTEM_THIRDPARTY
    ThirdParty/nlohmann/json.hpp
)

add_executable(Ecosystem
    ${ECOSYSTEM_SOURCES}
    ${ECOSYSTEM_HEADERS}
    ${ECOSYSTEM_THIRDPARTY}
    Config.json
)

source_group("Source Files"      FILES ${ECOSYSTEM_SOURCES})
source_group("Header Files"      FILES ${ECOSYSTEM_HEADERS})
source_group("ThirdParty"        FILES ${ECOSYSTEM_THIRDPARTY})
source_group("Resource Files"    FILES Config.json)

target_compile_features(Ecosystem PRIVATE cxx_std_20)
set_target_properties(Ecosystem PROPERTIES CXX_EXTENSIONS OFF)

target_include_directories(Ecosystem PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty
)

if(MSVC)
    target_compile_definitions(Ecosystem PRIVATE
        _CONSOLE
        UNICODE
        _UNICODE
        $<$<CONFIG:Debug>:_DEBUG>
        $<$<CONFIG:Release>:NDEBUG>
    )
    target_compile_options(Ecosystem PRIVATE
        /W3
        /sdl
        /permissive-
        $<$<CONFIG:Release>:/Gy /Oi>
    )

    set_property(TARGET Ecosystem PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

    set_target_properties(Ecosystem PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    )
else()
    target_compile_options(Ecosystem PRIVATE -Wall -Wextra)
endif()

# Copy Config.json next to the .exe so it runs when launched directly
add_custom_command(TARGET Ecosystem POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/Config.json"
        "$<TARGET_FILE_DIR:Ecosystem>/Config.json"
    COMMENT "Copying Config.json next to Ecosystem executable"
)
