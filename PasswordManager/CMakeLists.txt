cmake_minimum_required(VERSION 3.16)

project(PasswordManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Network)

add_executable(PasswordManager
    main.cpp

    # Core window
    core/PasswordManager.cpp
    core/PasswordManager.ui

    # Login
    Login/LoginPage.cpp
    Login/LoginPage.ui

    # Dashboard
    Dashboard/DashboardPage.cpp
    Dashboard/DashboardPage.ui

    # Settings
    Settings/SettingsPage.cpp
    Settings/SettingsPage.ui

    # Resources
    resources.qrc
   
   
    Signup/SignupPage.cpp
    Signup/SignupPage.ui
     
     AddNew/AddNewPage.cpp
     AddNew/AddNewPage.ui

     controller/PasswordController.cpp
     controller/PasswordController.h
     "database/PasswordRepository.cpp"

 "database/DatabaseManager.h" "database/DatabaseManager.cpp"
 "controller/AuthController.cpp" "database/UserRepository.h"
 "database/UserRepository.cpp" "database/PasswordRepository.h"  


 Settings/ManagePasswords/EditPasswordDialog.cpp
Settings/ManagePasswords/EditPasswordDialog.h
Settings/ManagePasswords/EditPasswordDialog.ui
 "core/PasswordItem.h"  "core/AppState.h" "core/AppState.cpp" "core/ipc/IpcServer.h" "core/ipc/IpcServer.cpp")
 target_include_directories(PasswordManager
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(PasswordManager
    PRIVATE Qt6::Widgets
    PRIVATE Qt6::Sql
    PRIVATE Qt6::Network
)

set_target_properties(PasswordManager
    PROPERTIES
        WIN32_EXECUTABLE TRUE
)