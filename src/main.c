#include <GLFW/glfw3.h>
#include <stdio.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

void error_callback(int error, const char *description) {
    eprintf("error: %s\n", description);
    (void)error;
}

int main(int argc, char **argv) {
    const char *name = (argc >= 1 ? argv[0] : "particle-system");

    glfwSetErrorCallback(error_callback);

    if (!glfwInit()) {
        eprintf("Failed init\n");
        return 1;
    }

    GLFWwindow *window = glfwCreateWindow(640, 480, name, NULL, NULL);
    
    if (!window) {
        eprintf("No window\n");
        glfwTerminate();
        return 1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();

    (void)argc;
}
