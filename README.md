# AURA | Arduino AI Assistant

AURA is an Arduino UNO–powered physical AI assistant driven by Python and Groq (AI). Just type a question in your terminal, and it will be displayed on your LCD! This is a very cool and fun project for beginners interested in Embedded Systems, Hardware, AI, and other related fields (like me!).



**FEATURES:**

-- Pressing Tactile Push Button initiates Conversation with AI

-- Green LED signals Ready mode, and Blue LED signals Thinking/Waiting mode

-- The Active Buzzer plays when triggered + when an answer arrives

-- The output plays horizontally on the LCD screen

-- Uses pyserial + requests from Python as well as Groq's openai/gpt-oss-20b model to generate instant AI answers



**READ FIRST:**

Before using AURA, make sure to swap in your free API key from https://console.groq.com/keys into the API_key_placeholder in the aura_brain.py file

Remember to also swap in your correct port number (swap w/ Serial_port_number_placeholder) in aura_brain.py, which you can check in Arduino IDE after connecting your Arduino UNO to your computer

Make sure to not remove or add hardware components to your breadboard while it is running (stay safe!)

Before attempting this project, learn the basics of engineering

If needed, use an LLM to help guide you through this

If you use any alternatives to some of the hardware parts for this project, it may alter other things, so keep that in mind

I nor the contributors are responsible for any issues with your AI Assistant project, so please consult and LLM and make sure all the hardware is configured properly before using the assistant

Please **DO NOT** share your Groq API key, and keep it somewhere safe where you are the only person who can access it

For any troubleshooting, ask an LLM, and double-check that your setup works in an online electronics/circuit simulator, like the one in Tinkercad (Free) which I used



**REQUIRED HARDWARE COMPONENTS:**

* Arduino UNO (1 pc) | (my personal choice is the Arduino UNO R3, but any works (always ask an LLM first!))
* Solderless Breadboard (1 pc)
* LCD 1602 display (1 pc) | (I personally used the LED 1602 w\\ the I2C backpack adapter, but a Parallel LCD 1602 should also be fine)
* Active Buzzer (1 pc) | (An active buzzer is the one with a peelable sticker on top with a sealed black bottom)
* Tactile Push Button (1 pc)
* Green LED (1 pc)
* Blue LED (1 pc)
* 220Ω Resistors (2 pc) | (220Ω on a 5-band resistor = Red, Red, Black, Black, Brown) 
* Female-to-Male Jumper Wires (4 pc) | (The jumpers with one side having a pin at the end and the other side having a hole for a pin)
* Male-to-Male Jumper Wires (7-10 pcs)



**REQUIRED SOFTWARE AND SERVICES:**

* Arduino IDE | (with the LiquidCrystal I2C library by Frank de Brabander)
* Python 3 | (with pyserial and requests libraries installed --> Enter in Terminal: python -m pip install pyserial requests)
* Groq API | (using the openai/gpt-oss-20b reasoning model for this, but feel free to use any other model or provider)



**IMPORTANT STEPS:**

1\. Connect Arduino Uno to Computer

2\. Upload Arduino Code

3\. Open Command Prompt, and type python with a space right after it, "python "

4\. Drag and drop the python file aura_brain.py to the command prompt



**WIRING DIAGRAM:**

```mermaid
flowchart LR
    subgraph UNO["Arduino UNO R3"]
        5V["5V"]
        GND["GND"]
        A4["A4 (SDA)"]
        A5["A5 (SCL)"]
        D6["D6"]
        D7["D7"]
        D8["D8"]
        D9["D9"]
    end

    RAIL["Breadboard (-) Ground Rail"]
    GND --> RAIL

    subgraph LCD["16x2 I2C LCD"]
        LCD_VCC["VCC"]
        LCD_GND["GND"]
        LCD_SDA["SDA"]
        LCD_SCL["SCL"]
    end

    5V --> LCD_VCC
    RAIL --> LCD_GND
    A4 --> LCD_SDA
    A5 --> LCD_SCL

    D6 --> GLED["Green LED (+)"] --> R1["220Ω Resistor"] --> RAIL
    D7 --> BLED["Blue LED (+)"] --> R2["220Ω Resistor"] --> RAIL
    D8 --> BTN["Push Button (Across Center Gap)"] --> RAIL
    D9 --> BUZ["Active Buzzer (+)"] --> RAIL
```



**BREADBOARD LAYOUT:**

```text
[ARDUINO UNO]                     [BREADBOARD]
   GND   ------------------------> [ - RAIL ] (Shared Ground)
   5V    ------------------------> [LCD VCC]
   A4    ------------------------> [LCD SDA]
   A5    ------------------------> [LCD SCL]
   GND   ------------------------> [LCD GND]

   D6    ----> [10e] --(Green LED +) [10a] | [11a] (Green LED -) -- [11e] --[220Ω]---> [ - RAIL ]
   D7    ----> [15e] --(Blue LED +)  [15a] | [16a] (Blue LED -)  -- [16e] --[220Ω]---> [ - RAIL ]

   D8    ----> [20a] --[ BUTTON ]-- [22f] --> [22j] ---------------------------------> [ - RAIL ]

   D9    ----> [26e] --(Buzzer +) [26a] | [28a] (Buzzer -) -- [28e] -----------------> [ - RAIL ]
```



**LICENSE:**

This project is open source under the **[MIT License](LICENSE)**, so feel free to fork, modify, and build upon it.




**EXTRA INFORMATION:**

This project was developed by **Krish Rathineswaran** on 12/28/2026

Thank you so much for your interest in my project, it would mean the world to me if I could get this repo to 1,000 stars!

