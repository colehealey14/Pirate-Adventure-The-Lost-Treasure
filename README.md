# Pirate-Adventure-The-Lost-Treasure

## Project Overview

Pirate Adventure: The Lost Treasure is a text-based adventure game developed using C and Assembly for the STM32 NUCLEO-L476RG development board.

Players take on the role of a pirate exploring an island, discovering hidden items, solving puzzles, and navigating dangerous locations in search of legendary treasure.

## Hardware and Software

- **Microcontroller:** STM32 NUCLEO-L476RG
- **Programming Languages:** C and Assembly
- **Development Environment:** System Workbench for STM32
- **Communication:** UART (USART2)
- **Serial Terminal:** CoolTerm

## Game Features

- Main menu and game instructions
- Character creation with player name and class selection
- Two difficulty settings: Easy and Hard
- Multiple explorable locations
- Interactive map displaying player location and discovered items
- Inventory system for collected items
- Three puzzles with difficulty-dependent challenges
- ASCII art and text-based game displays
- Multiple game-over scenarios and a victory ending

## Game Locations

Players can explore several areas throughout the adventure:

- **Island:** Starting area and main exploration hub
- **Shipwreck Cove:** Explore a wrecked ship and search for clues and items
- **Ancient Temple:** Navigate the temple and solve challenges
- **Treasure Chamber:** Reach the final area and complete the adventure

## Items and Character Classes

Players can discover important items, including:

- Hidden Key
- Stone Tablet

Players can select between two character classes:

- **Warrior**
- **Navigator**

The Navigator has access to additional clues to assist with puzzle-solving.

## Difficulty Settings

Players can choose between:

- **Easy Mode:** More forgiving puzzle attempts.
- **Hard Mode:** Fewer puzzle attempts and a greater challenge.

## Project Structure

- `Core/Inc` – Header files
- `Core/Src` – Main application and source code
- `Drivers` – STM32 hardware abstraction and peripheral drivers
- `startup` – Microcontroller startup files
- `myUSART2app.ioc` – STM32 configuration file
- `STM32L476RGTx_FLASH.ld` – Linker script

## How to Run

1. Open the project in System Workbench for STM32.
2. Ensure the STM32 NUCLEO-L476RG board is configured.
3. Build and compile the project.
4. Connect the board to your computer.
5. Open a serial terminal such as CoolTerm for Macbook.
6. Configure the serial connection for USART2 using the project's UART settings.
7. Run the program and follow the on-screen instructions.

## Project Objective

The objective of this project is to demonstrate embedded C programming, hardware interfacing, UART communication, program flow control, and the integration of C and Assembly in an interactive game.

---
