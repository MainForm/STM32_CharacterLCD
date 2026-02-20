
add_library(character_lcd
    STATIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/Src/CharacterLCD.cpp
)

target_include_directories(character_lcd
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Inc
)

target_link_libraries(character_lcd 
    PUBLIC
        stm32cubemx
)

target_compile_options(character_lcd PRIVATE
    # Add user defined compile options

    $<$<COMPILE_LANGUAGE:CXX>: -fno-rtti -fno-exceptions>   
)