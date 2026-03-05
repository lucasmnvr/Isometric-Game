#ifndef SHADERCLASS_CLASS_H
#define SHADERCLASS_CLASS_H

#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream> 
#include <iostream>
#include <cerrno>

using namespace std;

string get_file_contents(const char* filename);

class ShaderClass
{
public:
	GLuint ID;
	ShaderClass(const char* vertexFile, const char* fragmentFile);
	void Activate();
	void Delete();
};

#endif