

pack:
	zip -r xhalam16_thesis.zip ./thesis/bib-styles ./thesis/obrazky-figures ./thesis/template-fig ./thesis/fitthesis.cls ./thesis/Makefile ./thesis/*.tex ./thesis/*.bib \
		./thesis/zadani.pdf \
		./transpiler/doc/Doxyfile ./transpiler/README.md ./transpiler/Makefile ./transpiler/phpy_transpiler \
		./transpiler/src ./transpiler/tests ./transpiler/grammars \
		./transpiler/examples xhalam16_transpilers.pdf \
		README.md -x "*/.DS_Store" "*/.gitignore"

clean:
	rm -rf xhalam16_thesis.zip
