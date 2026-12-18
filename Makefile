CC             := gcc
CFLAGS         := -std=c11 -Wall -Wextra -Werror -g
CONTAINER_CMD  ?= podman
IMAGE_NAME     ?= lab002-bitwise-perms
CONTAINER_NAME ?= lab002-bitwise-perms-dev
CONTAINERFILE  := $(if $(wildcard Containerfile),Containerfile,Dockerfile)
VOLUME_FLAG    ?= :Z
TARGET         ?= test-c

.PHONY: help all build-c test-c clean \
	container-build container-up container-shell container-run container-exec \
	container-status container-logs container-stop container-rm container-destroy

help:
	@echo "Lab 002 (Build-First) — Gerenciador de Permissoes Bitwise em C"
	@echo ""
	@echo "  [Container — Podman]"
	@echo "  make container-build    Constroi a imagem ($(IMAGE_NAME))"
	@echo "  make container-up       Sobe container persistente em background ($(CONTAINER_NAME))"
	@echo "  make container-shell    Abre bash interativo no container em execucao"
	@echo "  make container-run      Roda 'make test-c' em container efemero (--rm)"
	@echo "  make container-exec     Roda um alvo no container ativo (ex.: make container-exec TARGET=test-c)"
	@echo "  make container-status   Mostra status do container e da imagem"
	@echo "  make container-logs     Exibe logs do container"
	@echo "  make container-stop     Para o container"
	@echo "  make container-rm       Para e remove o container"
	@echo "  make container-destroy  Remove container + imagem + artefatos locais (reset total)"
	@echo ""
	@echo "  [Build e Testes — C]"
	@echo "  make all                Compila e executa todos os testes (alias para test-c)"
	@echo "  make build-c            Compila c/perms.c + tests/test_perms.c -> build/test_perms"
	@echo "  make test-c             Compila e executa a suite de validacao"
	@echo "  make clean              Remove pasta build/"

all: test-c

build-c:
	@mkdir -p build
	$(CC) $(CFLAGS) -Ic c/perms.c tests/test_perms.c -o build/test_perms

test-c: build-c
	@echo "=== Executando bateria de testes (Lab 002 — Bitwise) ==="
	./build/test_perms

clean:
	rm -rf build

container-build:
	$(CONTAINER_CMD) build -t $(IMAGE_NAME) -f $(CONTAINERFILE) .

container-up:
	@if $(CONTAINER_CMD) ps -a --format '{{.Names}}' | grep -qx "$(CONTAINER_NAME)"; then \
		$(CONTAINER_CMD) start $(CONTAINER_NAME); \
	else \
		$(CONTAINER_CMD) run -d --name $(CONTAINER_NAME) \
			-v "$(CURDIR):/lab$(VOLUME_FLAG)" \
			-w /lab \
			$(IMAGE_NAME) sleep infinity; \
	fi
	@$(MAKE) --no-print-directory container-status

container-shell:
	$(CONTAINER_CMD) exec -it $(CONTAINER_NAME) bash

container-run:
	$(CONTAINER_CMD) run --rm \
		-v "$(CURDIR):/lab$(VOLUME_FLAG)" \
		-w /lab \
		$(IMAGE_NAME) make test-c

container-exec:
	$(CONTAINER_CMD) exec -it $(CONTAINER_NAME) make $(TARGET)

container-status:
	@echo "=== Container ==="
	@$(CONTAINER_CMD) ps -a --filter "name=^/$(CONTAINER_NAME)$$"
	@echo ""
	@echo "=== Imagem ==="
	@$(CONTAINER_CMD) images --filter "reference=$(IMAGE_NAME)"

container-logs:
	$(CONTAINER_CMD) logs $(CONTAINER_NAME)

container-stop:
	-$(CONTAINER_CMD) stop $(CONTAINER_NAME)

container-rm:
	-$(CONTAINER_CMD) rm -f $(CONTAINER_NAME)

container-destroy: container-rm clean
	-$(CONTAINER_CMD) rmi -f $(IMAGE_NAME)
