import subprocess
import sys
from pyngrok import ngrok
server_exe_path = r"/home/vasiliy/Documents/server/server"
process = subprocess.Popen(
    ["stdbuf", "-oL", "-eL", server_exe_path],
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    text=True
)

ngrok.set_auth_token("2MumHfJ2fXDCdzgZbzDzInbW9xa_22BaEktsU5KxSsp4zVcbZ")
listener = ngrok.connect(8080)
print(f"\n[NGROK LINK: ]{listener.public_url}\n")
try:
    for line in process.stdout:
        print(f"[SERVER LOG]: {line.strip()}")
except KeyboardInterrupt:
    print("\nОстаовка сервера...")
    process.terminate()


