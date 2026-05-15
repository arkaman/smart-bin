# Smart Bin 🧠🗑️

ESP32-based smart trash bin with a FastAPI backend and Telegram alerts.

The system monitors bin fill level using an ultrasonic sensor and sends state-based notifications when the bin status changes.

---

## Features

- Ultrasonic fill-level detection
- Smoothed sensor readings
- FastAPI backend API
- Telegram bot alerts
- State transition alert system
- WiFi auto reconnect
- JSON-based communication

---

## Architecture

```text
ESP32
  ↓
FastAPI Backend
  ↓
State Logic
  ↓
Telegram Alerts
````

---

## Project Structure

```text
smart-bin/
├── backend/
│   ├── .env
│   ├── .env.example
│   ├── main.py
│   └── requirements.txt
│
├── esp32/
│   ├── secrets.h
│   ├── secrets.example.h
│   └── trash_bin.ino
│
├── .gitignore
├── LICENSE
└── README.md
```

---

## Backend Setup

Install dependencies:

```bash
pip install -r requirements.txt
```

Or manually:

```bash
pip install fastapi uvicorn requests python-dotenv
```

Run the server:

```bash
uvicorn main:app --reload
```

Backend runs at:

```text
http://127.0.0.1:8000
```

Swagger docs:

```text
http://127.0.0.1:8000/docs
```

---

## Environment Variables

Create a `.env` file inside `backend/`:

```env
BOT_TOKEN=your_bot_token
CHAT_ID=your_chat_id
```

---

## ESP32 Setup

Install required libraries:

* WiFi
* HTTPClient
* ArduinoJson

Update `secrets.h`:

```cpp
const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";

const char* SERVER_URL =
    "http://YOUR_LOCAL_IP:8000/bin-status";
```

Find your local IP:

Linux:

```bash
ip addr
```

Example:

```text
192.168.1.5
```

---

## API Payload

```json
{
  "bin_id": "BIN_01",
  "fill_percentage": 82
}
```

---

## Alert States

| Fill % | State    |
| ------ | -------- |
| 0-39   | EMPTY    |
| 40-69  | NORMAL   |
| 70-89  | FULL     |
| 90-100 | CRITICAL |

Telegram alerts are sent only when the state changes.

---

## Testing Without Hardware

You can simulate requests using Postman.

POST request:

```text
http://127.0.0.1:8000/bin-status
```

Example body:

```json
{
  "bin_id": "BIN_01",
  "fill_percentage": 95
}
```
