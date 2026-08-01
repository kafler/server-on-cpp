#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <fstream>
#include <string>
#include <arpa/inet.h>
#include <vector>

std::string readFile(const std::string& filePath){
	std::string l;
	std::string result;
	std::ifstream f(filePath);
	if(f.is_open()){
		while(std::getline(f,l)){
			result += l + "\n";
		}
	}
	f.close();
	return result;
};
std::vector<char> readJpg(const std::string& filePath){
	std::ifstream file(filePath, std::ios::binary | std::ios::ate);
	if(!file.is_open()){
		std::cerr << "Не удалось открыть картинку" << "\n";
	}
	std::streamsize size = file.tellg();

	file.seekg(0, std::ios::beg);

	std::vector<char> buffer(size);
	if(file.read(buffer.data(), size)){
		std::cout << "файл успешно прочитан, размер: " << buffer.size() << " байт.";
	}
	return buffer;
}

int main(){
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);
	
	if(server_fd == -1){
		std::cerr << "Ошибка создания сокета!\n";
		return 1;
	}
	std::cout << "Сокет создан! Дескриптор: " << server_fd << std::endl;

	struct sockaddr_in address;
	socklen_t address_len = sizeof(address);
	memset(&address, 0, sizeof(address));

	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(8080);

	int opt = 1;
	if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1){
		std::cerr << "Ошибка setsockopt\n";
		close(server_fd);
		return 1;
	}

	if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1){
		std::cerr << "Ошибка bind! (возможно порт занят)\n";
		close(server_fd);
		return 1;
	}

	std::cout << "Сокет привязан к 0.0.0.0:8080!\n";
	
	if(listen(server_fd, 10) == -1){
		std::cerr << "Ошибка  listen\n";
		close(server_fd);
		return 1;
	}

	std::cout << "сервер слушает на порту 8080...\n";
	std::string htmlZ = readFile("index.html");
	const char* charHtml = htmlZ.c_str();
	while(true){
		int client_fd = accept(server_fd, nullptr, nullptr);
		if(client_fd == -1){
			std::cerr << "Ошибка acceopt!\n";
			continue;
		}
		struct sockaddr_in client_address;
		socklen_t client_address_len = sizeof(client_address);
		memset(&client_address, 0, client_address_len);
		std::cout << "клиент подключился!  дескриптор: " << client_fd << "\n";
		if(getpeername(client_fd, (sockaddr*)&client_address, &client_address_len) == -1){
			std::cerr << "ошибка получения ip adress" << std::endl;
			close(client_fd);
			continue;
		}
		char ip_str[INET_ADDRSTRLEN];
		if (inet_ntop(AF_INET, &(client_address.sin_addr), ip_str, INET_ADDRSTRLEN) != nullptr) {
			uint16_t port = ntohs(client_address.sin_port);
			std::cout << "ip adress -> " << ip_str << ":" << port << std::endl;
		}
		else{
			std::cerr << "ошибка конвертации порта" << "\n";
		}
		char buffer[4096] = {0};
		read(client_fd, buffer, sizeof(buffer)  -1);
		std::cout<< "=== запрос клиета===\n" << buffer << "\n";
		std::string response = 
			"HTTP/1.1 200 OK\r\n"
			"Content-Type: text/html; charset=utf-8\r\n"
			"\r\n";
		response += htmlZ;
		const char* responseChar = response.c_str();
		std::string requestStr = buffer;
		if(requestStr.find("GET /photo1.jpg HTTP/1.1") != std::string::npos){
			std::string responsePic = "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n\r\n";
			auto file_bytes = readJpg("photo1.jpg");
			std::string responseToPic(file_bytes.begin(), file_bytes.end());
			responsePic += responseToPic;
			write(client_fd, responsePic.data(), responsePic.size());
		}
		if(requestStr.find("GET /photo2.jpg HTTP/1.1") != std::string::npos){
			std::string responsePic = "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n\r\n";
			auto file_bytes = readJpg("photo2.jpg");
			std::string responseToPic(file_bytes.begin(), file_bytes.end());
			responsePic += responseToPic;
			write(client_fd, responsePic.data(), responsePic.size());
		}
		if(requestStr.find("GET /photo3.jpg HTTP/1.1") != std::string::npos){
			std::string responsePic = "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n\r\n";
			auto file_bytes = readJpg("photo3.jpg");
			std::string responseToPic(file_bytes.begin(), file_bytes.end());
			responsePic += responseToPic;
			write(client_fd, responsePic.data(), responsePic.size());
		}
		else{
			write(client_fd, responseChar, strlen(responseChar));
		}
		
		
		
		close(client_fd);
	}
	return 0;
	
}

