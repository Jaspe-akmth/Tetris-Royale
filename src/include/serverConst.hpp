#pragma once

constexpr int DB_SERVER_PORT = 2000;
constexpr int GAME_CTRL_PORT = 2001;
constexpr int MAX_PORT = 5000;

enum class statusInternetCode: int {
	SUCCESS_OK = 200,
	CREATED = 201,
	BAD_REQUEST = 400,
	NOT_FOUND = 404,
	INTERNAL_ERROR = 500
};
