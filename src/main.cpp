#include <stdio.h>
#include <stdlib.h>
#include <map>
#include <string>
#include "ObjectPrimitive.hpp"
#include "PlayerClass.hpp"
#include "CollisionBox.hpp"
//#include "tmxUtils.cpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


#include "Camera/Camera.h"



GLint WIDTH = 1920, HEIGHT = 1080;
double xPos, yPos;
std::map<std::string, bool> keysWASD = { {"keyW", false}, {"keyA", false}, {"keyS", false}, {"keyD", false} };
float speed = 200.0f;
bool facingRightDirection = true;
//std::vector<ObjectPrimitive> g_MapLayers;	
std::vector<CollisionBox> collisionBoxVector;

glm::vec2 playerPosition(0.0f, 0.0f);
glm::vec3 cameraPos = glm::vec3(playerPosition, 20.0f);
glm::vec3 cameraDir = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

Camera camera(cameraPos, cameraDir, cameraUp);

static void window_callback(GLFWwindow* window, int new_width, int new_height);
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
static void processInput(glm::vec2& objectPosition, float deltaTime);
bool CheckCollision(Player &player, CollisionBox &box);
//std::string FixTilesetPath(const std::string& path);

int main() {

	// Initialize GLFW

	if (!glfwInit()) {
		std::cout << "GLFW failed to initialize\n";
		glfwTerminate();
		return 1;
	}
	// Window Properties
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//GLFW_OPENGL_CORE_PROFILE for NO backward compatibility
	//GLFW_OPENGL_COMPAT_PROFILE for backward compatibility
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_FALSE);

	//Create window
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL Window", NULL, NULL);

	if (!window) {
		std::cout << "Failed to create GLFW window\n";
		glfwTerminate();
		return 1;
	}

	//Get framebuffer size
	int framebufferWidth, framebufferHeight;
	glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

	glfwMakeContextCurrent(window);

	//Initialize GLEW
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK) {
		std::cout << "Failed to initialize GLEW\n";
		glfwDestroyWindow(window);
		glfwTerminate();
		return 1;
	}

	glViewport(0, 0, framebufferWidth, framebufferHeight);

	unsigned long hexColor = 0x0e0216;
	GLfloat red = ((hexColor >> 16) & 0xFF) / 255.0f;
	GLfloat green = ((hexColor >> 8) & 0xFF) / 255.0f;
	GLfloat blue = (hexColor & 0xFF) / 255.0f;

	
	
	std::vector<GLfloat> verticesPlayer =
	{	//Vertex Coords		//Color Coords		 //Texture Coords
		0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
		0.5f, -0.5f, 0.0f,   0.3f, 0.0f, 0.0f,   1.0f, 0.0f,   // bottom right
		-0.5f, -0.5f, 0.0f,   0.3f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
		-0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f    // top left 
	};

	std::vector<GLuint> indicesPlayer =
	{
		3, 2, 1,	// first Triangle
		3, 1, 0,	// second Triangle
	};

	const float mapPixelWidth = 960.0f;  // 30 * 32
	const float mapPixelHeight = 640.0f;  // 20 * 32

	float halfMapW = mapPixelWidth * 0.5f;
	float halfMapH = mapPixelHeight * 0.5f;

	std::vector<GLfloat> verticesMap =
	{
		// top-left
		-halfMapW,  halfMapH, 0.0f,   0.43f, 0.18f, 0.18f,   0.0f, 1.0f,
		// bottom-left
		-halfMapW, -halfMapH, 0.0f,   0.43f, 0.18f, 0.18f,   0.0f, 0.0f,
		// bottom-right
		 halfMapW, -halfMapH, 0.0f,   0.43f, 0.18f, 0.18f,   1.0f, 0.0f,
		 // top-right
		  halfMapW,  halfMapH, 0.0f,   0.43f, 0.18f, 0.18f,   1.0f, 1.0f
	};

	std::vector<GLuint> indicesMap =
	{
		0, 1, 2,
		0, 2, 3
	};

	std::vector<GLfloat> verticesBox =
	{	//Vertex Coords
		0.1f,  0.1f, 0.0f,	// top right
		0.1f, -0.1f, 0.0f,	// bottom right
		-0.1f, -0.1f, 0.0f,	// bottom left
		-0.1f,  0.1f, 0.0f,	// top left 
	};

	std::vector<GLuint> indicesBox =
	{
		3, 2, 1,	// first Triangle
		3, 1, 0,	// second Triangle
	};

	
	Player player(verticesPlayer, indicesPlayer);
	player.setupShaders("player.vert", "player.frag");
	player.SetupBuffersWithTextures();
	player.LoadTextures("Resources/nun_sprite_sheet/nun_idle.png");
	player.LoadTextures("Resources/nun_sprite_sheet/nun_walk.png");
	player.LoadTextures("Resources/signalis_player/player_idle.png");
	player.LoadTextures("Resources/signalis_player/player_walk.png");

	ObjectPrimitive map(verticesMap, indicesMap);
	map.setupShaders("map.vert", "map.frag");
	map.SetupBuffersWithTextures();
	map.LoadTextures("Resources/map.png");

	Player enemy(verticesPlayer, indicesPlayer);
	enemy.setupShaders("player.vert", "player.frag");
	enemy.SetupBuffersWithTextures();
	enemy.LoadTextures("Resources/enemy/NightBorne_Idle.png");
	enemy.LoadTextures("Resources/enemy/NightBorne_Attack.png");


	collisionBoxVector.emplace_back(verticesBox, indicesBox);

	CollisionBox& box = collisionBoxVector.back();
	std::cout << "boxSize = " << box.getBoxSize().x << std::endl;
	
	/*
	//TEXTURES
	unsigned int texture;
	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	unsigned int playerTextureUniform = glGetUniformLocation(player.getProgramID(), "OurTexture");
	glUniform1i(playerTextureUniform, 0);


	//Texture parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//texture details
	stbi_set_flip_vertically_on_load(true);
	int texHeight, texWidth, nrChannels;
	unsigned char* data = stbi_load("Resources/nun_sprite_sheet/nun_idle.png", &texWidth, &texHeight, &nrChannels, 0);

	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		std::cout << "Loaded Texture succesfully\n";
	}
	else
	{
		std::cout << "Failed to load texture\n";
	}

	stbi_image_free(data);

	*/

	
	/*
	tmx::Map map;
	if (map.load("Resources/map..tmx"))
		std::cout << "Map loaded in\n";
	else
		std::cout << "Failed to load in map";

	tmx::Vector2u mapSize = map.getTileCount(); // in tiles	
	std::cout << "mapSize =" << mapSize << std::endl;
	tmx::Vector2u tileSize = map.getTileSize();  // in pixels
	std::cout << "tileSize =" << tileSize << std::endl;
	const std::vector<tmx::Tileset>& tilesets = map.getTilesets();	
	if (tilesets.empty())
	{
		std::cout << "Map has no tilesets!\n";
	}
	const tmx::Tileset& tileset = tilesets[0]; // assuming 1 tileset for now
	tmx::Vector2u tsSize = tileset.getImageSize();	
	std::string tilesetImagePath = FixTilesetPath(tileset.getImagePath());	
	std::cout << static_cast<std::string>(tilesetImagePath) << std::endl;

	const std::vector<std::unique_ptr<tmx::Layer> >& layers = map.getLayers();	
	
	for (std::size_t i = 0; i < layers.size(); ++i)
	{
		const tmx::Layer* baseLayer = layers[i].get();

		if (baseLayer->getType() != tmx::Layer::Type::Tile)
			continue; // skip non-tile layers

		const tmx::TileLayer& tileLayer = baseLayer->getLayerAs<tmx::TileLayer>();

		TileLayerData layerData = BuildTileLayerData(
			tileLayer,
			mapSize,
			tileSize,
			tileset
		);

		// Create an ObjectPrimitive for this layer
		g_MapLayers.emplace_back(layerData.vertices, layerData.indices);	

		// Work with the object stored in the vector
		ObjectPrimitive& layerObject = g_MapLayers.back();	

		layerObject.setupShaders("map.vert", "map.frag");	
		layerObject.SetupBuffersWithTextures();	
		layerObject.LoadTextures(tilesetImagePath.c_str());	
	}
	
	std::cout << "g_MapLayers[0] indices= " << g_MapLayers[0].getindicesSize() << "\n";
	*/

	glfwSetFramebufferSizeCallback(window, window_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetKeyCallback(window, key_callback);

	glfwMakeContextCurrent(window);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // solid rendering mode
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe rendering mode

	glm::mat4 model(1.0f);
	glm::mat4 view(1.0f);
	glm::mat4 projection(1.0f);
	glm::mat4 playerMVP(1.0f);


	
	glDisable(GL_CULL_FACE);
	float lastFrameTime = 0.0f;
	//Main loop
	while (!glfwWindowShouldClose(window)) {

		//Swap buffers
		glClearColor(red, green, blue, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT);	

		float currrentFrameTime = (float)glfwGetTime();
		float deltaTime = currrentFrameTime - lastFrameTime;
		lastFrameTime = currrentFrameTime;
		/*
		spriteFrameTime += deltaTime;
		float fps = 4.0f;
		int frameCount = 4;
		int frame = static_cast<int>(spriteFrameTime * fps) % frameCount;

		int rowsTotalNumber = 2;
		int columnsTotalNumber = 2;

		int currentColumn = frame % columnsTotalNumber;
		int currentRow = frame / columnsTotalNumber;	
		
		glm::vec2 frameSize(1.0f/columnsTotalNumber, 1.0f/rowsTotalNumber);
		glm::vec2 frameOffset(currentColumn * frameSize.x, currentRow * frameSize.y);
		*/
		//Poll events
		glfwPollEvents();
		processInput(playerPosition, deltaTime);
		//the color if something goes bad :))
		
		//GLfloat mapWidth = mapSize.x * tileSize.x;
		//GLfloat mapHeight = mapSize.y * tileSize.y;
		view = glm::lookAt(camera.getCameraPosition() + glm::vec3(playerPosition, 0.0f), camera.getCameraViewDirection() + glm::vec3(playerPosition, 0.0f), camera.getCameraUp());
		//projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / HEIGHT, 0.1f, 10000.0f);
		projection = glm::ortho((float)-WIDTH / 2, (float)WIDTH / 2, (float)-HEIGHT / 2, (float)HEIGHT / 2, -50.0f, 50.0f);
		//projection = glm::ortho(0.0f, mapWidth, 0.0f, mapHeight, -1.0f, 1.0f);
		
		glm::mat4 mapModel = glm::mat4(1.0f);
		mapModel = glm::scale(mapModel, glm::vec3(6.5f));
		mapModel = glm::translate(mapModel, glm::vec3(380.0f, -177.0f, 0.0f));
		//mapModel = glm::scale(mapModel, glm::vec3(400.0f));
		//mapModel = glm::scale(mapModel,glm::vec3(400.0f));
		//mapModel = glm::translate(mapModel, glm::vec3(0.0f, 0.0f, 0.0f));
		glUseProgram(map.getProgramID());
		glm::mat4 mapMVP = projection * view * mapModel;
		GLint mvpLoc = glGetUniformLocation(map.getProgramID(), "MVP");
		glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mapMVP));
		map.draw();
		/*
		for(std::size_t i = 0; i < g_MapLayers.size(); i++)
		{
			ObjectPrimitive& layerObject = g_MapLayers[i];
			GLuint program = layerObject.getProgramID();
			glUseProgram(program);	

			GLint mvpLoc = glGetUniformLocation(layerObject.getProgramID(), "MVP");
			glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mapMVP));


			layerObject.draw(0, Action::Idle, deltaTime);
		}
		*/
		/*
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glm::mat4 boxModel = glm::mat4(1.0f);		
		boxModel = glm::translate(boxModel, glm::vec3(0.0f, -400.0f, 0.0f));	
		glUseProgram(box.getProgramID());
		
		glm::mat4 boxMVP = projection * view * boxModel;	
		GLint boxLoc = glGetUniformLocation(box.getProgramID(), "MVPbox");	
		glUniformMatrix4fv(boxLoc, 1, GL_FALSE, glm::value_ptr(boxMVP));
		GLint boxWireColor = glGetUniformLocation(box.getProgramID(), "wireColor");	
		glUniform3fv(boxWireColor, 1, glm::value_ptr(glm::vec3(0.0f, 1.0f, 0.0f)));	

		box.draw();	
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);	
		*/
		box.setBoxPos(glm::vec2(0.0, -20.0f));

		glUseProgram(enemy.getProgramID());

		glm::mat4 enemyMODEL = glm::mat4(1.0f);
		enemyMODEL = glm::translate(enemyMODEL, glm::vec3(10.0f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(-400.0f, 400.0f, 1.0f));
		glm::mat4 enemyMVP = projection * view * enemyMODEL;
		GLint enemyLOC = glGetUniformLocation(enemy.getProgramID(), "MVP");
		glUniformMatrix4fv(enemyLOC, 1, GL_FALSE, glm::value_ptr(enemyMVP));
		enemy.draw(0, Action::EnemyIdle, deltaTime);	

		glUseProgram(player.getProgramID());	
	
		

		
		/*
		float ndcX = (xPos / WIDTH) * 2.0f - 1.0f;
		float ndcY = 1.0f - (yPos / HEIGHT) * 2.0f;
		glm::vec2 cursorNDC(ndcX, ndcY);
		glm::vec2 direction = cursorNDC - objectPosition;
		float angle = atan2(direction.y, direction.x);
		*/
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(playerPosition, 0.0f));
		//trans = glm::rotate(trans, angle, glm::vec3(0.0f, 0.0f, 1.0f));
		GLfloat direction = facingRightDirection ? 1.0f : -1.0f;
		model = glm::scale(model, glm::vec3(400.0f * direction, 400.0f, 1.0f));
		
		playerMVP = projection * view * model;
		GLint playerCameraLoc = glGetUniformLocation(player.getProgramID(), "MVP");
		glUniformMatrix4fv(playerCameraLoc, 1, GL_FALSE, glm::value_ptr(playerMVP));

		if (keysWASD["keyW"] || keysWASD["keyA"] || keysWASD["keyS"] || keysWASD["keyD"])
			player.draw(3, Action::Moving, deltaTime);
		else
			player.draw(2, Action::Idle, deltaTime);



		glfwSwapBuffers(window);



	}

	//Clean up and exit
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}

static void processInput(glm::vec2& playerPosition, float deltaTime)
{
	glm::vec2 moveDirection(0.0f);

	if (keysWASD["keyW"])
		moveDirection.y += 1.0f;
	if (keysWASD["keyA"])
		moveDirection.x -= 1.0f;
	if (keysWASD["keyS"])
		moveDirection.y -= 1.0f;
	if (keysWASD["keyD"])
		moveDirection.x += 1.0f;


	if (glm::length(moveDirection) > 0.0f)
	{
		moveDirection = glm::normalize(moveDirection);
		if (moveDirection.x > 0.0f)
			facingRightDirection = true;
		else if (moveDirection.x < 0.0f)
			facingRightDirection = false;
	}

	playerPosition += moveDirection * speed * deltaTime;
}

static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
	xPos = xpos;
	yPos = ypos;
}

static void window_callback(GLFWwindow* window, int new_width, int new_height)
{
	glViewport(0, 0, new_width, new_height);
	WIDTH = (GLint)new_width;
	HEIGHT = (GLint)new_height;

}

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	bool isPressed = (action == GLFW_PRESS || action == GLFW_REPEAT);

	switch (key)
	{
	case GLFW_KEY_W:
		keysWASD["keyW"] = isPressed;
		break;
	case GLFW_KEY_A:
		keysWASD["keyA"] = isPressed;
		break;
	case GLFW_KEY_S:
		keysWASD["keyS"] = isPressed;
		break;
	case GLFW_KEY_D:
		keysWASD["keyD"] = isPressed;
		break;
	case GLFW_KEY_ESCAPE:
		if (action == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);
		break;
	}
}
bool CheckCollision(Player& player, CollisionBox& box)
{
	bool collisionX = player.getPlayerPos().x + player.getPlayerBoxSize().x >= box.getBoxPos().x &&
		box.getBoxPos().x + box.getBoxSize().x >= player.getPlayerPos().x;
	// collision y-axis?
	bool collisionY = player.getPlayerPos().y + player.getPlayerBoxSize().y >= box.getBoxPos().y &&
		box.getBoxPos().y + box.getBoxSize().y >= player.getPlayerPos().y;
	// collision only if on both axes
	return collisionX && collisionY;
}
/*
std::string FixTilesetPath(const std::string& path)
{
	const std::string target = "Resources/";

	std::size_t pos = path.find(target);

	if (pos == std::string::npos)
	{
		// "Resources/" not found, return original
		return path;
	}

	return path.substr(pos);
}
*/
