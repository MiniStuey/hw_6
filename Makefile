CXX=g++ -std=c++23 -g

hw6: hw6_driver.cpp Record.h Operator.h Project.h
	${CXX} hw6_driver.cpp -o hw6

run: hw6
	./hw6

runv: hw6
	valgrind --leak-check=full ./hw6

clean:
	@echo "Cleaning..."
	rm -f hw6
