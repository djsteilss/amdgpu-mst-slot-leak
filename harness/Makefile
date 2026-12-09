all: h_stock h_fixed
h_stock: harness.c k_drm.inc k_helpers.inc k_dpms_orig.inc
	$(CC) -O1 -w -o $@ harness.c
h_fixed: harness.c k_drm.inc k_helpers.inc k_dpms_fixed.inc
	$(CC) -O1 -w -DFIXED -o $@ harness.c
test: all
	-./h_stock
	./h_fixed
clean:
	rm -f h_stock h_fixed
