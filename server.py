import subprocess
import sys
from pyngrok import ngrok
server_exe_path = r"exe_path"
process = subprocess.Popen(
    ["stdbuf", "-oL", "-eL", server_exe_path],
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    text=True
)

ngrok.set_auth_token("your auth token")
listener = ngrok.connect(8080)
print(f"\n[NGROK LINK: ]{listener.public_url}\n")
try:
    for line in process.stdout:
        print(f"[SERVER LOG]: {line.strip()}")
except KeyboardInterrupt:
    print("\nОстаовка сервера...")
    process.terminate()


