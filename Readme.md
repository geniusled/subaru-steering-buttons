### arduino based code for esp32 to map steering wheel buttons from 2018 forester to newer headunit with android auto

# Details
after upgrading the clarion 2018 radio from the car to a 2019 model harman kardon which support android auto, the steering controls are no longer working correctly and buttons are mis mapped.
the buttons work with 2 strings of resistors in series and buttons short them to ground, causing a different voltage to appear for each pressed. additionally, the 2019 radio used does not support the "menu" and "back" buttons present on the steering. To solve this, i made this setup with things i had on hand (esp32 and a bunch of resistors). this is an option that does not require me to change the steering wheel buttons to another part number and only requires some wiring behind the radio need to be addressed.


### Pinouts
esp32 devkit c v1   
inputs: (analog), need 1k hardware pullup to 3.3v   
34,35   
connect to swc1 and swc2 from steering wheel

outputs: (digital), becomes resistor ladders   
output A: 16,17,18,19,21   
output B: 22,23,25,26   
need to be connected to strings of resistors, refer to schematic

### supported output buttons:  
seek >  
seek <  
vol +  
vol -  
Mute  
Source  
Off Hook  
On Hook  
Talk  