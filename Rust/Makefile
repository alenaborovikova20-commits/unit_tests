.PHONY: all run test lint benchmark coverage coverage_classes clean
all: run test lint benchmark coverage
run:
	cargo run
test:
	cargo test -- --nocapture
lint:
	cargo fmt
	cargo clippy --all-targets
benchmark:
	cargo bench --bench benchmark
coverage:
	cargo llvm-cov --lib --html --output-dir coverage/total --fail-under-lines 85
coverage_classes:
	@set -e; for name in array flist dlist queue stack hash_table avl; do \
		cargo llvm-cov clean --workspace; \
		cargo llvm-cov --lib --html --output-dir coverage/$$name -- $${name}_test; \
	done
clean:
	cargo clean
	rm -rf coverage
