PYTHON ?= python3

.PHONY: all run test clean

all:
	@echo "Python project: use make run or make test."

run:
	$(PYTHON) src/ipcalc2.py 192.168.1.42 28

test:
	sh tests/test.sh '$(PYTHON) src/ipcalc2.py'

clean:
	@echo "No compiled output to clean."
