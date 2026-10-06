# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.22)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Componentes de infraestrutura e drivers ficam um nível abaixo de components/,
# então precisam ser registrados explicitamente.
set(EXTRA_COMPONENT_DIRS components/infrastructure components/drivers)

# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
project(embarcado-bumblebee)
