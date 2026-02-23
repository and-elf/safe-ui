
project(safe-ui-examples-tiny)

add_executable(safe-ui-examples-tiny main.cpp)
target_include_directories(safe-ui-examples-tiny PRIVATE ${MAIN_PROJECT_DIR}/include)
target_link_libraries(safe-ui-examples-tiny safe-ui)