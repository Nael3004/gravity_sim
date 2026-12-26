#include "renderer.h"

Renderer::Renderer(int width, int height, glm::vec3 cam_pos, std::string name) {
    scr_width = width;
    scr_height = height;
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

    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    program_ = std::make_unique<Shader>(SHADER_DIR "/shader.vert", SHADER_DIR "/shader.frag");
    camera_ = std::make_unique<Camera>(cam_pos);
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, buffer_s * 4 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    lastX = scr_width / 2.0f;
    lastY = scr_height / 2.0f;

    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, framebuffer_size_callback);
    glfwSetCursorPosCallback(window_, mouse_callback);
    glfwSetScrollCallback(window_, scroll_callback);
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    lastFrame_ = glfwGetTime();
}

Renderer::~Renderer() {
    program_.reset();
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
    glfwDestroyWindow(window_);
    glfwTerminate();
}

double Renderer::beginFrame() {
    double t = glfwGetTime();
    deltaTime_ = std::min(t - lastFrame_, 0.25);   // clamp huge stalls
    lastFrame_ = t;
    glfwPollEvents();
    processInput(window_);
    return deltaTime_;
}

void Renderer::draw(const std::vector<Body>& bodies) {
    scratch_.clear();
    int count = 0;
    for (const Body &b: bodies) {
        count++;
        scratch_.push_back(static_cast<float>(b.pos.x()));
        scratch_.push_back(static_cast<float>(b.pos.y()));
        scratch_.push_back(static_cast<float>(b.pos.z()));
        scratch_.push_back(static_cast<float>(b.radius));
    }
    size_t s = scratch_.size();

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    if (count > (int) buffer_s) {
        buffer_s = std::max<size_t>(buffer_s * 2, bodies.size());
        glBufferData(GL_ARRAY_BUFFER, buffer_s * 4 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    }

    glBufferSubData(GL_ARRAY_BUFFER, 0, s * sizeof(float), scratch_.data());

    program_->use();

    // pass projection matrix to shader (note that in this case it could change every frame)
    glm::mat4 projection = glm::perspective(glm::radians(camera_->Zoom), (float)scr_width / (float)scr_height, 0.1f, 100.0f);
    glm::mat4 view = camera_->GetViewMatrix();
    glm::mat4 viewProj = projection * view;
    program_->setMat4("uViewProj", viewProj);
    program_->setFloat("uPointScale", 400.0f);

    glDrawArrays(GL_POINTS, 0, count);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    // -------------------------------------------------------------------------------
    glfwSwapBuffers(window_);
}

void Renderer::pushTrailPoint(Trail& t, const glm::vec3& p) {
    t.head = (t.head + 1) % t.capacity;
    glNamedBufferSubData(t.vbo, t.head * sizeof(glm::vec3), sizeof(glm::vec3), &p);
    t.count = std::min(t.count + 1, t.capacity);
}

void Renderer::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    Renderer* t = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    t->scr_width = width;
    t->scr_height = height;
    glViewport(0, 0, width, height);
}

void Renderer::processInput(GLFWwindow *window)
{
    float dt = static_cast<float>(deltaTime_);
    
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera_->ProcessKeyboard(FORWARD, dt);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera_->ProcessKeyboard(BACKWARD, dt);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera_->ProcessKeyboard(LEFT, dt);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera_->ProcessKeyboard(RIGHT, dt);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void Renderer::mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    Renderer* t = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (t->firstMouse)
    {
        t->lastX = xpos;
        t->lastY = ypos;
        t->firstMouse = false;
    }

    float xoffset = xpos - t->lastX;
    float yoffset = t->lastY - ypos; // reversed since y-coordinates go from bottom to top

    t->lastX = xpos;
    t->lastY = ypos;

    t->camera_->ProcessMouseMovement(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void Renderer::scroll_callback(GLFWwindow* window, double, double yoffset)
{
    Renderer* t = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    t->camera_->ProcessMouseScroll(static_cast<float>(yoffset));
}

bool Renderer::shouldClose() const { return glfwWindowShouldClose(window_); }