# STM32 traffic light and pedestrian crossing

I programmed a 32-bit STM32F411 microcontroller in C to coordinate vehicle lights and a push-button pedestrian crossing. I developed the firmware in STM32CubeIDE and used STM32CubeProgrammer to flash the board.

[Watch the board demonstration (MP4, 92 seconds, silent)](Demo.mp4) · [Read the application code](main.c)

## What happens when someone presses the button?

The GPIO interrupt signals a FreeRTOS task through a CMSIS-RTOS2 thread flag. The task records a pending request. At the end of the vehicle red phase, it checks the request before returning to green. TIM2 provides a one-second timing signal.

| State | Vehicles | Pedestrians | Duration |
|---|---|---|---:|
| Normal traffic | Green | Red | 30 s |
| Transition | Yellow | Red | 10 s |
| Request check at end of phase | Red | Red | 30 s |
| Crossing, if requested | Red | Green | 20 s |
| Clearance after crossing | Red | Red | 1 s |

Without a request, the cycle returns to vehicle green after 70 seconds. A crossing extends the cycle to 91 seconds. These are the programmed timings.

## Reading the firmware

- `ChangeState` updates both sets of GPIO outputs and resets the elapsed time.
- `HAL_GPIO_EXTI_Callback` and `HAL_TIM_PeriodElapsedCallback` signal the task.
- `StartDefaultTask` handles the events and advances the five-state controller.

This is a lab prototype. The switch interrupt is configured for both edges, so a release can also register a request. The source is an application excerpt. Rebuilding requires the matching board pin definitions, STM32 HAL, FreeRTOS configuration, startup code and linker script from the CubeIDE project.
