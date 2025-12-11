Hello, this is for the light turn-on components for the Isee Glasses
First, make sure you have all this downloaded 
Arduino Ide
Macrodroid - for the light action and trigger to work
Node Ide  1.0 (12e) for ESP8266
CPU1201 - if you can't  get a reaction when you connect the ESP 8266

Then upload code to your ESP8266
Open up the serial monitor, hit reset on the ESP
It will show you the IP address you need to access it. 

In the code, change it to any available wifi network that you can communicate with two devices
Then get the ESP IP addy

difficult part
Setting up the Voice control

I used Google Assistant, but it may work simply with Siri- Who knows, eh
First, set up a routine that takes you to the Macrodroid app
In the macrodroid app, set up a trigger(for on - when the app is open)  and an action that goes to the website http://IP/on and also same for off
For the of,f make the trigger when the app is closed and action that goes to the website http://IP/off

There you have it  voice-activated light control 
