from pymodbus.client import ModbusTcpClient
from zeroconf import Zeroconf, ServiceBrowser, ServiceListener
import time
import csv
import os
from datetime import datetime

SERVICE_TYPE = "_modbus._tcp.local."
HOST_FILTER = "mmw03"

READ_INTERVAL = 60.0  # segundos
CSV_FILE = "mmw03_log.csv"
SLAVE_ID = 1

# Blocos válidos do seu ESP/MMW03
BLOCKS = [
    (0, 16),    # 0..15
    (20, 16),   # 20..35
    (40, 16),   # 40..55
    (60, 18),   # 60..77
    (0x3000, 3) # status, seq, age
]


class MDNSListener(ServiceListener):
    def __init__(self):
        self.ip = None
        self.port = 502
        self.name = None

    def add_service(self, zeroconf, type_, name):
        if HOST_FILTER.lower() in name.lower():
            info = zeroconf.get_service_info(type_, name)
            if info and info.addresses:
                self.ip = ".".join(map(str, info.addresses[0]))
                self.port = info.port
                self.name = name
                print(f"[mDNS] Encontrado: {name} -> {self.ip}:{self.port}")


def find_device(timeout=10):
    zeroconf = Zeroconf()
    listener = MDNSListener()
    ServiceBrowser(zeroconf, SERVICE_TYPE, listener)

    print("[mDNS] Procurando dispositivo...")
    t0 = time.time()

    try:
        while listener.ip is None:
            if time.time() - t0 > timeout:
                return None, None, None
            time.sleep(0.2)
        return listener.ip, listener.port, listener.name
    finally:
        zeroconf.close()


def build_register_list():
    regs = []
    for start, length in BLOCKS:
        regs.extend(range(start, start + length))
    return regs


def ensure_csv_header(csv_file, regs):
    if os.path.exists(csv_file) and os.path.getsize(csv_file) > 0:
        return

    header = ["timestamp"] + [f"reg_{r}" for r in regs]

    with open(csv_file, "a", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(header)
        f.flush()


def read_blocks(client):
    values = {}

    for start, length in BLOCKS:
        rr = client.read_holding_registers(start, length, slave=SLAVE_ID)

        if rr.isError():
            raise RuntimeError(f"Erro na leitura do bloco start={start} len={length}")

        for i, value in enumerate(rr.registers):
            values[start + i] = value

    return values


def format_terminal_line(timestamp, values):
    status = values.get(0x3000, "")
    seq = values.get(0x3001, "")
    age = values.get(0x3002, "")
    return f"{timestamp} | STATUS={status} SEQ={seq} AGE={age}"


def write_csv_row(csv_file, regs, values, timestamp):
    row = [timestamp] + [values.get(r, "") for r in regs]

    with open(csv_file, "a", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(row)
        f.flush()


def connect_client(ip, port, timeout=3):
    client = ModbusTcpClient(ip, port=port, timeout=timeout)
    if client.connect():
        return client
    return None


def main():
    regs = build_register_list()
    ensure_csv_header(CSV_FILE, regs)

    client = None
    current_ip = None
    current_port = None

    while True:
        try:
            if client is None:
                ip, port, name = find_device(timeout=10)

                if not ip:
                    print("[mDNS] Dispositivo não encontrado. Tentando novamente em 5 s...")
                    time.sleep(5)
                    continue

                current_ip = ip
                current_port = port

                print(f"[TCP] Conectando em {name} ({current_ip}:{current_port})...")
                client = connect_client(current_ip, current_port)

                if client is None:
                    print("[TCP] Falha ao conectar. Nova tentativa em 5 s...")
                    time.sleep(5)
                    continue

                print("[TCP] Conectado.")

            timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

            values = read_blocks(client)

            print(format_terminal_line(timestamp, values))
            write_csv_row(CSV_FILE, regs, values, timestamp)

            time.sleep(READ_INTERVAL)

        except KeyboardInterrupt:
            print("\nEncerrado pelo usuário.")
            break

        except Exception as e:
            print(f"[ERRO] {e}")
            try:
                if client is not None:
                    client.close()
            except Exception:
                pass

            client = None
            time.sleep(3)

    if client is not None:
        client.close()


if __name__ == "__main__":
    main()