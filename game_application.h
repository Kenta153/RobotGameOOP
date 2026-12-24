#ifndef ROBOT_GAME_GAME_APPLICATION_H_
#define ROBOT_GAME_GAME_APPLICATION_H_

class ConsoleInput;

class GameApplication {
public:
	int Run();

private:
	template <typename Renderer>
	void RunGame(ConsoleInput& input, Renderer& renderer);
};

#endif
