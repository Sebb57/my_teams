cmake_minimum_required(VERSION 3.20)
project(myteams LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_SKIP_RPATH TRUE)
set(CMAKE_SKIP_BUILD_RPATH TRUE)

set(ROOT_DIR ${CMAKE_SOURCE_DIR})
set(INC_DIR ${ROOT_DIR}/include)
set(LIBS_DIR ${ROOT_DIR}/libs)

add_library(myteams_core STATIC
    src/server/Store.cpp
    # src/server/UserRepo.cpp
    # src/server/MessageRepo.cpp
    # src/server/TeamRepo.cpp
    # src/server/ChannelRepo.cpp
    # src/server/ThreadRepo.cpp
    # src/server/ReplyRepo.cpp
    src/server/clientSession.cpp
    src/empty.cpp
)
target_include_directories(myteams_core PUBLIC ${INC_DIR} ${INC_DIR}/server )
target_link_libraries(myteams_core PUBLIC ${PQXX_LIBRARIES})
target_compile_options(myteams_core PRIVATE -fPIC)

add_library(myteams_server_core STATIC
    src/server/server.cpp
    src/server/connectionManager.cpp
    src/server/setNonBlocking.cpp
    src/server/parser.cpp
)
target_compile_options(myteams_core PRIVATE -fPIC)
target_include_directories(myteams_server_core PUBLIC ${INC_DIR} ${INC_DIR}/server)
target_link_libraries(myteams_server_core PUBLIC myteams_core)

add_executable(myteams_server
    src/server/main.cpp
)
target_include_directories(myteams_server PRIVATE ${INC_DIR} ${INC_DIR}/server)
target_link_options(myteams_server PRIVATE -rdynamic)
target_link_directories(myteams_server PRIVATE ${LIBS_DIR}/myteams)
target_link_libraries(myteams_server PRIVATE myteams_server_core myteams)
set_target_properties(myteams_server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

add_library(myteams_cli_core STATIC
    src/cli/cli.cpp
    src/cli/parser.cpp
)
target_include_directories(myteams_cli_core PUBLIC ${INC_DIR} ${INC_DIR}/cli ${LIBS_DIR}/myteams)

add_executable(myteams_cli
    src/cli/main.cpp
)
target_include_directories(myteams_cli PRIVATE ${INC_DIR} ${INC_DIR}/cli)
target_link_libraries(myteams_cli PRIVATE myteams_cli_core ${LIBS_DIR}/myteams/libmyteams.so readline)
set_target_properties(myteams_cli PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

add_library(cmd_help MODULE
    src/commands/help.cpp
)
target_include_directories(cmd_help PRIVATE ${INC_DIR})
target_link_libraries(cmd_help PRIVATE myteams_core)
set_target_properties(cmd_help PROPERTIES
    PREFIX ""
    OUTPUT_NAME "help"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_login MODULE
    src/commands/login.cpp
)
target_include_directories(cmd_login PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_login PRIVATE myteams_core)
set_target_properties(cmd_login PROPERTIES
    PREFIX ""
    OUTPUT_NAME "login"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_logout MODULE
    src/commands/logout.cpp
)
target_include_directories(cmd_logout PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_logout PRIVATE myteams_core)
set_target_properties(cmd_logout PROPERTIES
    PREFIX ""
    OUTPUT_NAME "logout"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_users SHARED src/commands/users.cpp)
target_include_directories(cmd_users PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_users PRIVATE myteams_core)
set_target_properties(cmd_users PROPERTIES
    PREFIX ""
    OUTPUT_NAME "users"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_user MODULE
    src/commands/user.cpp
)
target_include_directories(cmd_user PRIVATE ${INC_DIR})
target_link_libraries(cmd_user PRIVATE myteams_core)
set_target_properties(cmd_user PROPERTIES
    PREFIX ""
    OUTPUT_NAME "user"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_send SHARED
    src/commands/send.cpp
)
target_include_directories(cmd_send PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_send PRIVATE myteams_core)
set_target_properties(cmd_send PROPERTIES
    PREFIX ""
    OUTPUT_NAME "send"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_messages SHARED
    src/commands/messages.cpp
)
target_include_directories(cmd_messages PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_messages PRIVATE myteams_core)
set_target_properties(cmd_messages PROPERTIES
    PREFIX ""
    OUTPUT_NAME "messages"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_subscribe SHARED
    src/commands/subscribe.cpp
)
target_include_directories(cmd_subscribe PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_subscribe PRIVATE myteams_core)
set_target_properties(cmd_subscribe PROPERTIES
    PREFIX ""
    OUTPUT_NAME "subscribe"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_subscribed SHARED
    src/commands/subscribed.cpp
)
target_include_directories(cmd_subscribed PRIVATE ${INC_DIR})
target_link_libraries(cmd_subscribed PRIVATE myteams_core)
set_target_properties(cmd_subscribed PROPERTIES
    PREFIX ""
    OUTPUT_NAME "subscribed"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_unsubscribe SHARED
    src/commands/unsubscribe.cpp
)
target_include_directories(cmd_unsubscribe PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_unsubscribe PRIVATE myteams_core)
set_target_properties(cmd_unsubscribe PROPERTIES
    PREFIX ""
    OUTPUT_NAME "unsubscribe"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_use MODULE
    src/commands/use.cpp
)
target_include_directories(cmd_use PRIVATE ${INC_DIR})
target_link_libraries(cmd_use PRIVATE myteams_core)
set_target_properties(cmd_use PROPERTIES
    PREFIX ""
    OUTPUT_NAME "use"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_create SHARED
    src/commands/create.cpp
)
target_include_directories(cmd_create PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_create PRIVATE myteams_core)
set_target_properties(cmd_create PROPERTIES
    PREFIX ""
    OUTPUT_NAME "create"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_list MODULE
    src/commands/list.cpp
)
target_include_directories(cmd_list PRIVATE ${INC_DIR})
target_link_libraries(cmd_list PRIVATE myteams_core)
set_target_properties(cmd_list PROPERTIES
    PREFIX ""
    OUTPUT_NAME "list"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

add_library(cmd_info SHARED
    src/commands/info.cpp
)
target_include_directories(cmd_info PRIVATE ${INC_DIR} ${LIBS_DIR}/myteams)
target_link_libraries(cmd_info PRIVATE myteams_core)
set_target_properties(cmd_info PROPERTIES
    PREFIX ""
    OUTPUT_NAME "info"
    LIBRARY_OUTPUT_DIRECTORY ${LIBS_DIR}
)

# find_package(PkgConfig REQUIRED)
# pkg_check_modules(PQXX REQUIRED libpqxx)
# pkg_check_modules(PQ REQUIRED libpq)

target_link_libraries(myteams_core PUBLIC ${PQXX_LIBRARIES} ${PQ_LIBRARIES})

target_include_directories(myteams_core PUBLIC ${PQXX_INCLUDE_DIRS} ${PQ_INCLUDE_DIRS})

target_link_libraries(myteams_core PUBLIC uuid)