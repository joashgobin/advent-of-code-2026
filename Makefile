.PHONY: format
format:
	find . -type f -name "*.c" -exec clang-format -i {} +
