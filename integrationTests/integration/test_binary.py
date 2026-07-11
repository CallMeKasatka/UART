import os
import subprocess
import pytest

# Абсолютный путь к бинарнику
BINARY = r"C:\Users\GOATTY\Documents\CallMeKasatka23\build\Desktop_Qt_6_7_0_MinGW_64_bit-Release\panzerknacker.exe"

TEMP_PACKET = bytes([0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85])   # Температура 23.5 °C
FUEL_PACKET = bytes([0xAA, 0x03, 0x02, 0xDC, 0x05, 0xB1])   # Топливо 1500 ml
CRC_ERROR_PACKET = bytes([0xAA, 0x03, 0x01, 0xEB, 0x00, 0x00])  # Неправильная CRC


def run_binary(input_bytes):
    proc = subprocess.Popen(
        [BINARY],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE
    )
    stdout, stderr = proc.communicate(input=input_bytes)
    return stdout.decode('utf-8'), stderr.decode('utf-8'), proc.returncode


def test_temperature():
    input_data = bytes([0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85])
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Temperature: 23.5 °C" in out
    assert "Total packets: 1" in out
    assert "Valid packets: 1" in out
    assert "CRC errors: 0" in out


def test_crc_error():
    input_data = bytes([0xAA, 0x03, 0x01, 0xEB, 0x00, 0x00])
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Temperature: no data" in out
    assert "Total packets: 1" in out
    assert "Valid packets: 0" in out
    assert "CRC errors: 1" in out


def test_multiple_packets():
    input_data = bytes([
        0xAA, 0x03, 0x01, 0xEB, 0x00, 0x85,
        0xAA, 0x03, 0x02, 0xDC, 0x05, 0xB1
    ])
    out, err, code = run_binary(input_data)
    assert "Fuel: 1500 ml" in out
    assert "Total packets: 2" in out
    assert "Valid packets: 2" in out

def test_two_temperature_packets():
    """Два пакета температуры подряд."""
    input_data = TEMP_PACKET + TEMP_PACKET
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Temperature: 23.5 °C" in out
    assert "Total packets: 2" in out
    assert "Valid packets: 2" in out
    assert "CRC errors: 0" in out


def test_two_fuel_packets():
    """Два пакета топлива подряд."""
    input_data = FUEL_PACKET + FUEL_PACKET
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Fuel: 1500 ml" in out
    assert "Total packets: 2" in out
    assert "Valid packets: 2" in out
    assert "CRC errors: 0" in out


def test_mixed_with_crc_error():
    """Один корректный, один с ошибкой CRC, один корректный."""
    input_data = TEMP_PACKET + CRC_ERROR_PACKET + FUEL_PACKET
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Temperature: 23.5 °C" in out
    assert "Fuel: 1500 ml" in out
    assert "Total packets: 3" in out
    assert "Valid packets: 2" in out
    assert "CRC errors: 1" in out


def test_ignore_invalid_start():
    """Пакет с неверным стартовым байтом игнорируется, следующий обрабатывается."""
    invalid_packet = bytes([0xBB, 0x03, 0x01, 0xEB, 0x00, 0x85])
    input_data = invalid_packet + TEMP_PACKET
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Temperature: 23.5 °C" in out
    assert "Total packets: 1" in out
    assert "Valid packets: 1" in out
    assert "CRC errors: 0" in out


def test_empty_input():
    """Пустой ввод не должен вызывать ошибок."""
    out, err, code = run_binary(b'')
    assert code == 0
    assert err == ''


def test_large_input():
    """Пять пакетов (чередование температуры и топлива)."""
    input_data = TEMP_PACKET + FUEL_PACKET + TEMP_PACKET + FUEL_PACKET + TEMP_PACKET
    out, err, code = run_binary(input_data)
    assert code == 0
    assert "Total packets: 5" in out
    assert "Valid packets: 5" in out
    assert "CRC errors: 0" in out
    assert "Temperature: 23.5 °C" in out
    assert "Fuel: 1500 ml" in out