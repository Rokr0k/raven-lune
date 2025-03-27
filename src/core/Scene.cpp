#include "Scene.hpp"
#include "App.hpp"

using namespace rl;

Scene::Scene(App &app) : m_app(app) {}

Scene::~Scene() {}

void Scene::init() {}

void Scene::draw() {}

void Scene::onkeydown(const SDL_KeyboardEvent &key) {}

void Scene::onkeyup(const SDL_KeyboardEvent &key) {}
