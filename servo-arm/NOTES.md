# ADC
- At the moment current reading are done using ACS712 current sensor, which outputs an analog voltage read by ADC
	- The board supports 5 servos, so 5 ADC reading. 4 of these are done with ADC1 and the last one using ADC2.
	- ADC1 has **8 channels**, so there is no need to use ADC2 and two DMAs
- ACS712 is a **5V** device optimized for up to **5A** of current with resolution of 185mV/A
	- At **5A** the output voltage is $2.5V + 5A * 0.185 \frac{V}{A} = 3.425V$
	- This could damage STM pins!
- ACS712 has a voltage offset, which is especially visible at low currents
	- To prevent this consider a calibration routine for every ADC channel

# Servos
- Currently, there is no way to cut power to the servos in case of exceeding current limit
	- Consider adding FETs to the power stage or to every servo separatelly 
	- These could be tied to the same pins as debug leds

# Firmware
- Define a propper protocol of data communication
- Read through TODOs
	- The code expects five element in receive data. Add error handling
	- Handle command receive buffer edgecases
	- The current implementation of echoing could be improved
	- Define strict sizes for buffers