#include "renderer.h"

Renderer::Renderer(int width, int height, std::string name) {
    if (!glfwInit()) { std::cout << "Failed to initate GLFW" << std::endl; exit(1); }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);
    window_ = win;

    if (!window_) { glfwTerminate(); std::cout << "Failed to create GLFW window" << std::endl; exit(1); }
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { std::cout << "Failed to initialize GLAD" << std::endl; exit(1); }

    glEnable(GL_PROGRAM_POINT_SIZE);
    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window_, framebuffer_size_callback);  

    program_ = std::make_unique<Shader>(SHADER_DIR "/shader.vert", SHADER_DIR "/shader.frag");
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, buffer_s * 4 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

Renderer::~Renderer() {
    program_.reset();
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
    glfwDestroyWindow(window_);
    glfwTerminate();
}

void Renderer::draw(const std::vector<Body>& bodies) {
    scratch_.clear();
    for (const Body &b: bodies) {
        scratch_.push_back(static_cast<float>(b.pos.x()));
        scratch_.push_back(static_cast<float>(b.pos.y()));
        scratch_.push_back(static_cast<float>(b.pos.z()));
        scratch_.push_back(static_cast<float>(b.radius));
    }
    int s = scratch_.size();

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    if (buffer_s < s) {
        buffer_s *= 2;
        glDeleteBuffers(1, &vbo_);
        glBufferData(GL_ARRAY_BUFFER, buffer_s, NULL, GL_DYNAMIC_DRAW);
    }

    glBufferSubData(GL_ARRAY_BUFFER, 0, s, scratch_.data());

    program_->use();
    glDrawArrays(GL_POINTS, 0, s);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    // -------------------------------------------------------------------------------
    glfwSwapBuffers(window_);
    glfwPollEvents();
}

void framebuffer_size_callback(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}  

bool Renderer::shouldClose() const { return glfwWindowShouldClose(window_); }