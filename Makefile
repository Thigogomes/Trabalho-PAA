# Makefile - compila e roda todos os casos de teste da Mochila 0/1
#
# Uso:
#   make                      compila
#   make testes               compila, roda todos os casos e gera resultados.txt
#   make testes TIMEOUT=3     muda o limite por caso (segundos)
#   make testes SRC=BranchAndBound.cpp OUT=resultados_bb.txt
#   make clean                remove binario e resultados

SRC     ?= Backtracking.cpp
DIR     ?= casos_teste
TIMEOUT ?= 10
OUT     ?= resultados.txt

CXX      = g++
CXXFLAGS = -std=c++17 -O2
BIN      = $(basename $(SRC))_bin

.PHONY: all testes clean

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $<

testes: $(BIN)
	@test -d $(DIR) || { echo "Pasta '$(DIR)' nao encontrada."; exit 1; }
	@echo "Resultados - $(SRC)" > $(OUT)
	@echo "Data: $$(date '+%d/%m/%Y %H:%M:%S') | Limite por caso: $(TIMEOUT)s" >> $(OUT)
	@echo >> $(OUT)
	@printf "%-28s %4s %8s %10s %-8s %14s %14s %12s\n" \
		"Arquivo" "N" "Valor" "Gabarito" "Status" "Nos explor." "Nos podados" "Tempo (ms)" >> $(OUT)
	@printf '%s\n' "--------------------------------------------------------------------------------------------------------------" >> $(OUT)
	@total=0; ok=0; errados=0; timeouts=0; \
	for f in $(DIR)/*.txt; do \
		nome=$$(basename "$$f"); \
		n=$$(head -n1 "$$f" | awk '{print $$1}'); \
		gab=$$(awk -F, -v a="$$nome" '$$1==a {print $$4}' $(DIR)/gabarito.csv 2>/dev/null); \
		[ -z "$$gab" ] && gab="-"; \
		saida=$$(timeout $(TIMEOUT) ./$(BIN) < "$$f" 2>/dev/null); rc=$$?; \
		total=$$((total+1)); \
		if [ $$rc -eq 124 ]; then \
			timeouts=$$((timeouts+1)); \
			printf "%-28s %4s %8s %10s %-8s %14s %14s %12s\n" "$$nome" "$$n" "-" "$$gab" "TIMEOUT" "-" "-" ">$(TIMEOUT)000" >> $(OUT); \
			echo "  $$nome: TIMEOUT"; continue; \
		fi; \
		valor=$$(echo "$$saida" | awk -F': ' '/^Valor otimo/ {print $$2}'); \
		nos=$$(echo "$$saida"   | awk -F': ' '/^Nos explorados/ {print $$2}'); \
		pod=$$(echo "$$saida"   | awk -F': ' '/^Nos podados/ {print $$2}'); \
		tempo=$$(echo "$$saida" | awk -F': ' '/^Tempo/ {print $$2}'); \
		if [ "$$gab" = "-" ]; then status="SEM_GAB"; \
		elif [ "$$valor" = "$$gab" ]; then status="OK"; ok=$$((ok+1)); \
		else status="ERRADO"; errados=$$((errados+1)); fi; \
		printf "%-28s %4s %8s %10s %-8s %14s %14s %12s\n" "$$nome" "$$n" "$$valor" "$$gab" "$$status" "$$nos" "$$pod" "$$tempo" >> $(OUT); \
		echo "  $$nome: $$status"; \
	done; \
	echo >> $(OUT); \
	echo "Resumo: $$total casos | $$ok corretos | $$errados errados | $$timeouts timeout" >> $(OUT); \
	echo; echo "Pronto. Resultados em: $(OUT)"

clean:
	rm -f *_bin $(OUT)