extern putchar, flush;

hello = "Hello, World!";


main() {
	auto ptr;
	ptr = &hello;
	while (*ptr != 0) {
		putchar(*ptr);
	}
	flush();
	return 0;
}