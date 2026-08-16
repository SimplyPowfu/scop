#include <iostream>
#include <vector>
#include <QOpenGLFunctions>

namespace shader
{
	GLuint compileShader(GLenum type, const char *source, QOpenGLFunctions *gl)
	{
		// 1. Crea l'oggetto shader vuoto nella GPU
		GLuint shader = gl->glCreateShader(type);

		// 2. Associa il codice sorgente
		gl->glShaderSource(shader, 1, &source, nullptr);

		// 3. Compila lo shader
		gl->glCompileShader(shader);

		// 4. Verifica lo stato della compilazione
		GLint success;
		gl->glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			GLint logLength = 0;
			gl->glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
			std::vector<char> log(logLength);
			gl->glGetShaderInfoLog(shader, logLength, nullptr, log.data());

			std::cerr << "Errore di compilazione Shader ("
					<< (type == GL_VERTEX_SHADER ? "Vertex" : "Fragment") << "):\n"
					<< log.data() << std::endl;

			gl->glDeleteShader(shader);
			return 0;
		}

		return shader;
	}

	GLuint createShaderProgram(const char *vertexSource, const char *fragmentSource, QOpenGLFunctions *gl)
	{
		// Compila entrambi gli shader
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource, gl);
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource, gl);

		if (!vertexShader || !fragmentShader)
			return 0;

		// 1. Crea il Programma GPU
		GLuint program = gl->glCreateProgram();

		// 2. Collega i due shader al programma
		gl->glAttachShader(program, vertexShader);
		gl->glAttachShader(program, fragmentShader);

		// 3. Esegue il link tra Vertex e Fragment shader
		gl->glLinkProgram(program);

		// 4. Verifica lo stato del linking
		GLint success;
		gl->glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (!success)
		{
			GLint logLength = 0;
			gl->glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
			std::vector<char> log(logLength);
			gl->glGetProgramInfoLog(program, logLength, nullptr, log.data());

			std::cerr << "Errore di Linking dello Shader Program:\n"
					<< log.data() << std::endl;

			gl->glDeleteProgram(program);
			program = 0;
		}

		// 5. Una volta linkati nel programma, i singoli moduli shader si possono liberare
		gl->glDeleteShader(vertexShader);
		gl->glDeleteShader(fragmentShader);

		return program;
	}
};