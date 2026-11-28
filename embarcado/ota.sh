#!/bin/bash
# Compila e grava o firmware por Wi-Fi. Antes: conectar o PC na rede do robô (painel em http://192.168.4.1).
# A primeira gravação com OTA (ou depois de mudar partitions.csv) precisa ser por USB: idf.py flash.
cd "$(dirname "$0")" || exit 1

# ESP-IDF não ativado no terminal: pega as variáveis do activate_idf_*.sh mais novo do EIM. Ele não aceita ser
# carregado (source) de dentro de um script; com -e imprime as variáveis, uma por linha. O PATH dele não traz o
# PATH atual nem o Python do IDF, então só soma o que falta.
if [ -z "$IDF_PATH" ]; then
    f=$(ls ~/.espressif/tools/activate_idf_v*.sh 2>/dev/null | sort -V | tail -1)
    [ -n "$f" ] || { echo "ESP-IDF não encontrado: ative com activate_idf_*.sh (EIM) ou export.sh" >&2; exit 1; }
    while IFS= read -r var; do
        case "$var" in
            PATH=*) idf_path_dirs=${var#PATH=} ;;
            *) export "$var" ;;
        esac
    done < <(bash "$f" -e)
    export PATH="$IDF_PYTHON_ENV_PATH/bin:$idf_path_dirs:$PATH"
fi

set -e
# No terminal o idf.py é uma função do shell, que não chega aos scripts: chama direto.
python "$IDF_PATH/tools/idf.py" build
curl --fail --data-binary @build/embarcado-bumblebee.bin http://192.168.4.1/api/ota
echo
