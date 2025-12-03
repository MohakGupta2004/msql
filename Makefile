build:
	gcc main.c -o ./bin/msql
clean:
	rm -rf ./bin/msql
run: build
	./bin/msql
