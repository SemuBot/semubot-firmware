# Servo driver firmware for Servo Arm Controller project
To be opened for editing in STM32CubeIDE. For uploading firmware and debugging use STM32CubeProgrammer alongside STlink

## Commands
The commands are sent in plain text format over USB-to-UART interface. The available commands with their argments are:
| Command | Description                                 | Parameters                     | Type     | Full form                            |
| :------ | :------------------------------------------ | :----------------------------- | :------- | :----------------------------------- |
| `ECH`   | Echo the content of the message back        | `msg`                          | `str`    | `"ECH:msg\r\n"`                      |
| `DEG`   | Set the target degree for servos            | `deg1:deg2:deg3:deg4:deg5`     | `float`  | `"DEG:deg1:deg2:deg3:deg4:deg5\r\n"` |
| `PER`   | Set the period for each angle change        | `per1:per2:per3:per4:per5\r\n` | `uint16` | `"PER:per1:per2:per3:per4:per5\r\n"` |
| `LIM`   | Set the current limit (only for monitoring) | `lim1:lim2:lim3:lim4:lim5`     | `float`  | `"LIM:lim1:lim2:lim3:lim4:lim5\r\n"` |
| `STP`   | Stop the servos at current position         | `None`                         | `None`   | `STP\r\n`                            |
