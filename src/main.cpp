#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/CCMenuItemSpriteExtra.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

static int soundCount = 0;

static void play(char const* file) {
    soundCount++;
    // stops the same sound stacking when many objects change at once
    static std::unordered_map<std::string, std::chrono::steady_clock::time_point> last;
    auto now = std::chrono::steady_clock::now();
    if (now - last[file] < std::chrono::milliseconds(60)) return;
    last[file] = now;
    FMODAudioEngine::sharedEngine()->playEffect(file);
}

class $modify(LevelEditorLayer) {
    GameObject* createObject(int id, CCPoint pos, bool noUndo) {
        auto obj = LevelEditorLayer::createObject(id, pos, noUndo);
        if (obj) play("place.wav"_spr);
        return obj;
    }
};

class $modify(EditorUI) {
    void onDeleteSelected(CCObject* s) { EditorUI::onDeleteSelected(s); play("delete.wav"_spr); }
    void onDuplicate(CCObject* s) { EditorUI::onDuplicate(s); play("duplicate.wav"_spr); }
    void doCopyObjects(bool a) { EditorUI::doCopyObjects(a); play("copy.wav"_spr); }
    void doPasteObjects(bool withColor) { EditorUI::doPasteObjects(withColor); play("paste.wav"_spr); }
    void undoLastAction(CCObject* s) { EditorUI::undoLastAction(s); play("undo.wav"_spr); }
    void redoLastAction(CCObject* s) { EditorUI::redoLastAction(s); play("redo.wav"_spr); }
    void zoomIn(CCObject* s) { EditorUI::zoomIn(s); play("zoom_in.wav"_spr); }
    void zoomOut(CCObject* s) { EditorUI::zoomOut(s); play("zoom_out.wav"_spr); }
    void selectObject(GameObject* o, bool filter) { EditorUI::selectObject(o, filter); play("select.wav"_spr); }
    void deselectAll() {
        bool had = m_selectedObject || (m_selectedObjects && m_selectedObjects->count() > 0);
        EditorUI::deselectAll();
        if (had) play("deselect.wav"_spr);
    }
    void moveObject(GameObject* o, CCPoint offset) { EditorUI::moveObject(o, offset); play("move.wav"_spr); }
    void rotateObjects(CCArray* objs, float angle, CCPoint pivot, bool lock) { EditorUI::rotateObjects(objs, angle, pivot, lock); play("rotate.wav"_spr); }
    void onGroupSticky(CCObject* s) { EditorUI::onGroupSticky(s); play("link.wav"_spr); }
    void onUngroupSticky(CCObject* s) { EditorUI::onUngroupSticky(s); play("unlink.wav"_spr); }
    void toggleMode(CCObject* s) { EditorUI::toggleMode(s); play("tab.wav"_spr); }
};

class $modify(CCMenuItemSpriteExtra) {
    void activate() {
        bool inEditor = LevelEditorLayer::get() != nullptr;
        int before = soundCount;
        CCMenuItemSpriteExtra::activate();
        // only click if the button did not already make its own sound
        if (inEditor && before == soundCount) play("button.wav"_spr);
    }
};
