# Project Apex

A single-player AI racing game prototype built in Unreal Engine. The player races an AI-controlled opponent around a racing track. A 3-2-1-GO countdown starts the race, checkpoints must be crossed in order, and the first car across the finish line wins.

## Demo Video

▶️ [Watch Project Apex — AI Racing Game Demo](https://youtu.be/58M9Z7j9bzU)

## Screenshots

| | |
|---|---|
| ![Race win screen](Screenshots/projectapex%20race%20win.png) | ![Race lose screen](Screenshots/projectapex%20race%20lose.png) |
| Race win screen | Race lose screen |

## Gameplay

```mermaid
flowchart LR
    A[Race Initialization] --> B[Countdown]
    B --> C[GO]
    C --> D[Racing]
    D --> E[Checkpoint Validation]
    E --> F[Finish-Line Detection]
    F --> G[Winner Determination]
    G --> H[Race Finished]
```

## Systems

### AI opponent
- AI-controlled vehicle that follows 23 predefined waypoints.
- Waypoint actors placed in the level are collected and ordered by their assigned index.
- Steering is calculated from the direction to the current target waypoint and converted into a normalized steering input.
- Throttle and brake are controlled automatically.
- When the vehicle reaches a waypoint it advances to the next one, and it stops after completing the route.

### Race management
- Automatic race initialization and a 3-2-1-GO countdown.
- Player and AI vehicles are locked until the race starts, and a race-start event releases them.
- Sequential checkpoint validation: each checkpoint has an index, and only the next expected checkpoint advances the player's progress, so checkpoints cannot be skipped.
- Finish-line detection and winner detection for the player and the AI.
- A race-finished state prevents more than one winner, and both vehicles are stopped when the race ends.

### User interface
- Race countdown widget.
- Race result widgets for a player win and for an AI win.

## Project structure

| Asset | Responsibility |
|---|---|
| `ProjectApexPawn` | C++ vehicle pawn foundation |
| `TP_VehicleAdvPawn5` | Player vehicle Blueprint |
| `BP_ApexAICar` | AI vehicle Blueprint |
| `BP_ApexAIController` | AI navigation and vehicle control |
| `BP_ApexWaypoint` | Waypoint actor and waypoint index |
| `BP_RaceStart` | Race initialization and countdown |
| `BP_RaceFinish` | Finish detection and winner management |
| `WBP_RaceCountdown` | Race countdown interface |
| `WBP_RaceFinished` | Race result interface |
| `WBP_YouLose` | AI victory result interface |

Most of the gameplay logic is built with Blueprint visual scripting on top of a C++ vehicle pawn.

## Scope

A focused single-player prototype with one player vehicle and one AI opponent. Multiplayer, advanced racing simulation and additional game modes are outside the current scope.

## Building

Requirements: Unreal Engine with C++ support, and Visual Studio with the "Game development with C++" workload.

1. Clone the repository.
2. Right-click the `.uproject` file and choose **Generate Visual Studio project files**.
3. Open the generated `.sln` file and build the project in the **Development Editor** configuration.
4. Open the `.uproject` file and press Play.

> Note: this repository contains the C++ source, project configuration and documentation. Blueprint and level assets are not included because of their size.

## Credits

Built on Epic's Vehicle Advanced template, which provides the vehicle foundation.

## Links

- Portfolio: https://deepak-game-dev.github.io
- YouTube channel: https://www.youtube.com/@DeepakGameDev
- LinkedIn: https://www.linkedin.com/in/deepak-game-dev/
