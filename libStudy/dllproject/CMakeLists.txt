add_library(CruxDll SHARED "dllproject.cpp")

add_custom_command(TARGET CruxDll POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:App>/dll"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:CruxDll>"
        "$<TARGET_FILE_DIR:App>/dll/CruxDll.dll"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_SOURCE_DIR}/python_app"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:CruxDll>"
        "${CMAKE_SOURCE_DIR}/python_app/CruxDll.dll"
)