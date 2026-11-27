#!/bin/sh
# Compila e grava o firmware por Wi-Fi. Antes: conectar o PC na rede do robô (painel em http://192.168.4.1).
# A primeira gravação com OTA (ou depois de mudar partitions.csv) precisa ser por USB: idf.py flash.
set -e
cd "$(dirname "$0")"
idf.py build
curl --fail --data-binary @build/embarcado-bumblebee.bin http://192.168.4.1/api/ota
echo
