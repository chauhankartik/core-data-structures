.PHONY: help build-c test-c san-c build-java test-java test clean

help:
	@echo "Core Data Structures (C11 & Java 11)"
	@echo ""
	@echo "Targets:"
	@echo "  make test-c [MODULE=<name>]    Compile and run C unit tests"
	@echo "  make san-c  [MODULE=<name>]    Compile and run C tests with ASan + UBSan"
	@echo "  make test-java [SUITE=<name>]  Compile and run Java tests (e.g. LinearTest)"
	@echo "  make build-c                   Compile all C test binaries"
	@echo "  make build-java                Compile all Java sources and tests"
	@echo "  make test                      Run all C and Java tests"
	@echo "  make clean                     Remove build outputs"

build-c:
	@$(MAKE) -C c build

test-c:
	@$(MAKE) -C c test MODULE="$(MODULE)"

san-c:
	@$(MAKE) -C c san MODULE="$(MODULE)"

build-java:
	@mkdir -p java/out
	@javac -encoding UTF-8 -Xlint:all -d java/out \
		$$(find java/src java/tests -name '*.java' | sort)
	@echo "[java] Compiled successfully -> java/out"

test-java: build-java
	@java -ea -cp java/out com.coreds.TestRunner $(SUITE)

test: test-c test-java

clean:
	@$(MAKE) -C c clean
	@rm -rf java/out
	@echo "[clean] Done"
