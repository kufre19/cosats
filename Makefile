FILES := "src/main.cpp" "src/Agent/agent.cpp"
OBJ_FILES := "main.o" "agent.o"

agent:$(OBJ_FILES)
	g++ $(OBJ_FILES) -o agent


$(OBJ_FILES):
	g++ -Wall -c $(FILES) 


clean:
	rm -f $(OBJ_FILES)

