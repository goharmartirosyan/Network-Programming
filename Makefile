C_PROJECTS := tcp-port-scanner tcp-server-models select-tcp-server tcp-http-clients

.PHONY: all test clean $(C_PROJECTS)

all: $(C_PROJECTS)

$(C_PROJECTS):
	$(MAKE) -C projects/$@

test:
	$(MAKE) -C projects/ipv4-subnet-calculator test
	$(MAKE) -C projects/tcp-port-scanner test

clean:
	@for project in $(C_PROJECTS); do $(MAKE) -C projects/$$project clean || exit $$?; done
