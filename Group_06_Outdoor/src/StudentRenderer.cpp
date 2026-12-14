#define GLM_ENABLE_EXPERIMENTAL

#include <glad/glad.h>

#include "MyCameraManager.h"
#include "OutdoorAssetLoader.h"
#include "OutdoorGui.h"
#include "OutdoorRenderer.h"
#include "OutdoorShaderManager.h"
#include "OutdoorState.h"
#include "SceneManager.h"
#include "ViewFrustumSceneObject.h"
#include "framework/Framework.h"
#include "terrain/MyTerrain.h"

namespace {
    OutdoorState g_state;
}

bool outdoorInitialize(GLuint) {
    // Enable all 1,000 fireflies by default so --player_only ranking runs render all 1,000
    Framework::frame.lightCount = Framework::MaxFireflies;
    g_state.savedPixelProcessIdHandle = SceneManager::Instance()->m_fs_pixelProcessIdHandle;

    return initOutdoorShaders(g_state) && initOutdoorAssets(g_state) && initOutdoorTargets(g_state);
}

void outdoorGui(INANOA::MyCameraManager* cameras) {
    renderOutdoorGui(g_state, cameras);
}

void outdoorRender(MyTerrain* terrain, ViewFrustumSceneObject* frustum,
                   INANOA::MyCameraManager* cameras) {
    renderOutdoorScene(g_state, terrain, frustum, cameras);
}

void outdoorDestroy() {
    destroyOutdoorShaders(g_state);
    destroyOutdoorAssets(g_state);
    destroyOutdoorTargets(g_state);
}

void outdoorSmokeConfigure(int frame, INANOA::MyCameraManager* cameras) {
    configureOutdoorSmokeFrame(g_state, frame, cameras);
}

bool outdoorSmokeCheck(int frame) {
    return checkOutdoorSmokeFrame(g_state, frame);
}
