import serial
import requests
import time

#config
SERIAL_PORT = "Serial_port_number_placeholder"  #ex.: "COM3" or "COM4" on Windows or "/dev/cu.usbmodem1101" on Mac
BAUD_RATE = 9600
GROQ_API_KEY = "API_key_placeholder" #follow the steps in the READ.me
MODEL = "openai/gpt-oss-120b"

def ask_groq(question):
    url = "https://api.groq.com/openai/v1/chat/completions"
    headers = {
        "Authorization": f"Bearer {GROQ_API_KEY}",
        "Content-Type": "application/json"
    }
    payload = {
        "model": MODEL,
        "reasoning_effort": 'low',
        "messages": [
            {
                "role": "system",
                "content": "You are AURA, a concise smart assistant. Keep answers brief (under 120 characters) and use plain ASCII text only (no emojis or special symbols) because your output displays on a tiny 16x2 LCD screen."
            },
            {
                "role": "user",
                "content": question
            }
        ],
        "max_tokens": 500
    }
    
    try:
        response = requests.post(url, headers=headers, json=payload, timeout=10)
        response.raise_for_status()
        data = response.json()
        return data["choices"][0]["message"]["content"].strip()
    except Exception as e:
        return f"API Error: {str(e)[:30]}"

def main():
    print("Connecting to AURA...")
    try:
        arduino = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        time.sleep(2) #wait for the Arduino to reboot after serial connection
        print("AURA Connected! Press the physical button on your breadboard.")
    except Exception as e:
        print(f"Failed to connect to {SERIAL_PORT}: {e}")
        return

    while True:
        if arduino.in_waiting > 0:
            line = arduino.readline().decode('utf-8', errors='ignore').strip()
            if line == "ASK":
                print("\n[Button Pressed!]")
                user_question = input("Ask AURA a question: ")
                print("Thinking...")
                
                answer = ask_groq(user_question)
                print(f"AURA says: {answer}")
                
                #sends answer back to the Arduino
                arduino.write((answer + "\n").encode('ascii', errors='ignore'))

if __name__ == "__main__":
    main()
