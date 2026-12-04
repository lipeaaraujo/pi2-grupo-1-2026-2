# Compila a estratégia real (components/application/strategy.c) como biblioteca para o PC.
C := ../components
INC := -Istub -I$(C)/application/include -I$(C)/interfaces/include -I$(C)/infrastructure/events/include
SRC := $(C)/application/strategy.c sim_api.c

build/libstrategy.so: $(SRC) $(wildcard $(C)/application/include/*.h) $(wildcard $(C)/interfaces/include/*.h) $(C)/infrastructure/events/include/events.h stub/esp_err.h
	@mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Wno-unused-parameter -O2 -shared -fPIC $(INC) $(SRC) -o $@

clean:
	rm -rf build
.PHONY: clean
