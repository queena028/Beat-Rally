from arduino.app_bricks.web_ui import WebUI
from arduino.app_utils import App, Bridge

ui = WebUI(api_path_prefix="/api")


def frame(bits: str):
    if len(bits) != 104 or set(bits) - {"0", "1"}:
        return {"ok": False}
    return {"ok": bool(Bridge.call("rally", bits))}


ui.expose_api("POST", "/frame", frame)
App.run()
