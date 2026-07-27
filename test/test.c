// test.c
int global;

int compute(int x) {
	global = x;		// store
	return global + 1;	// load
}

int main() {
	int a = 42;		// store (stack)
	int b = compute(a);	// load + call
	return b;
}
