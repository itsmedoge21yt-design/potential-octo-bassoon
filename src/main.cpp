#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

static void play(char const* file) {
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
};
