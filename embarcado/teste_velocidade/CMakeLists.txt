cmake_minimum_required(VERSION 3.22)

# Teste de velocidade dos motores, separado do firmware de luta. Reaproveita os componentes do firmware principal.
set(EXTRA_COMPONENT_DIRS ../components ../components/infrastructure ../components/drivers)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

idf_build_set_property(MINIMAL_BUILD ON)
project(teste_velocidade)
