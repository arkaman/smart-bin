from fastapi import FastAPI
from pydantic import BaseModel
from dotenv import load_dotenv
import requests
import os

load_dotenv()

app = FastAPI()

BOT_TOKEN = os.getenv("BOT_TOKEN")
CHAT_ID = os.getenv("CHAT_ID")

class BinData(BaseModel):
    bin_id: str
    fill_percentage: int

# Stores previous state of each bin
bin_states = {}

def send_telegram_message(message: str):

    url = f"https://api.telegram.org/bot{BOT_TOKEN}/sendMessage"

    payload = {
        "chat_id": CHAT_ID,
        "text": message
    }

    response = requests.post(url, json=payload)

    return response.json()

def get_bin_state(fill):

    if fill < 40:
        return "EMPTY"

    elif fill < 70:
        return "NORMAL"

    elif fill < 90:
        return "FULL"

    return "CRITICAL"

def generate_message(state, bin_id, fill):

    messages = {
        "EMPTY":
            f"✅ Bin {bin_id} has been emptied.\nCurrent fill: {fill}%",

        "NORMAL":
            f"🗑️ Bin {bin_id} is filling normally.\nCurrent fill: {fill}%",

        "FULL":
            f"⚠️ Bin {bin_id} is almost full.\nCurrent fill: {fill}%",

        "CRITICAL":
            f"🚨 URGENT: Bin {bin_id} needs immediate cleaning!\nCurrent fill: {fill}%"
    }

    return messages[state]

@app.get("/")
def home():
    return {"status": "Server running"}

@app.post("/bin-status")
def bin_status(data: BinData):

    bin_id = data.bin_id
    fill = data.fill_percentage

    current_state = get_bin_state(fill)

    previous_state = bin_states.get(bin_id)

    response_data = {
        "bin_id": bin_id,
        "fill_percentage": fill,
        "current_state": current_state
    }

    # Send alert ONLY if state changed
    if previous_state != current_state:

        message = generate_message(
            current_state,
            bin_id,
            fill
        )

        telegram_response = send_telegram_message(message)

        bin_states[bin_id] = current_state

        response_data["alert_sent"] = True
        response_data["telegram"] = telegram_response

    else:
        response_data["alert_sent"] = False

    return response_data