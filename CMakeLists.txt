cmake_minimum_required(VERSION 3.10)
project(RobotGame CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/third_party)

add_executable(robot_game
    main.cpp
    game_application.cpp
    bounded_value.cpp
    computer_controller.cpp
    choice_menu.cpp
    console_input.cpp
    console_renderer.cpp
    custom_file_renderer.cpp
    game_loop.cpp
    player_controller.cpp
    game_modifiers.cpp
    inventory.cpp
    level.cpp
    level_factory.cpp
    movement_system.cpp
    path_finder.cpp
    position.cpp
    robot.cpp
    save_manager.cpp
    config/key_config.cpp
    field/cell.cpp
    field/game_field.cpp
    levels/file_level_generator.cpp
    logging/single_file_policy.cpp
    logging/split_file_policy.cpp
    skills/skill_factory.cpp
    skills/skill_far_hit.cpp
    skills/skill_heal.cpp
    skills/skill_hit_around.cpp
    skills/skill_teleport.cpp
    status/status_factory.cpp
    status/status_attack_boost.cpp
    status/status_base.cpp
    status/status_burning.cpp
    status/status_item_pickup.cpp
    status/status_overload.cpp
    status/status_shield.cpp
    status/status_slow.cpp
    items/item_factory.cpp
    items/item_attack.cpp
    items/item_energy.cpp
    items/item_heal.cpp
)

file(COPY config/keys.json config/theme.json DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/config)
file(COPY levels/level1.txt levels/level2.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/levels)

option(ROBOT_GAME_SINGLE_LOG "Write all logs into one file" OFF)
if(ROBOT_GAME_SINGLE_LOG)
    target_compile_definitions(robot_game PRIVATE ROBOT_GAME_SINGLE_LOG)
endif()
