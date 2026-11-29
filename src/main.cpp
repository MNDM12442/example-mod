#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/EffectGameObject.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
using namespace geode::prelude;

// --- Pad touch ripple -------------------------------------------------------
class $modify(PlayerObject) {
	void bumpPlayer(float p0, int p1, bool p2, GameObject* pad) {
		PlayerObject::bumpPlayer(p0, p1, p2, pad);
		auto lel = LevelEditorLayer::get();
		if (!lel || !pad || m_gameLayer != lel) return;
		auto wave = CCCircleWave::create(10.f, 45.f, 0.3f, false);
		wave->setPosition(pad->getPosition());
		lel->m_objectLayer->addChild(wave, 100);
	}
};

// --- Camera shake -----------------------------------------------------------
// shortcut: offsets m_objectLayer only (background doesn't shake), upgrade if needed
static float s_left = 0.f, s_wait = 0.f, s_str = 0.f, s_int = 0.f;
static CCPoint s_off;

static float rnd() { return rand() / (float)RAND_MAX * 2.f - 1.f; }

class $modify(EffectGameObject) {
	void triggerObject(GJBaseGameLayer* layer, int p1, gd::vector<int> const* p2) {
		EffectGameObject::triggerObject(layer, p1, p2);
		if (m_objectID == 1520 && layer == LevelEditorLayer::get()) { // 1520 = Shake trigger
			s_left = m_duration;
			s_str = m_shakeStrength;
			s_int = m_shakeInterval;
			s_wait = 0.f;
		}
	}
};

class $modify(LevelEditorLayer) {
	void update(float dt) {
		LevelEditorLayer::update(dt);
		if (s_left <= 0.f) return;
		s_left -= dt;
		s_wait -= dt;
		if (s_wait <= 0.f) {
			s_off = ccp(rnd(), rnd()) * s_str;
			s_wait = s_int;
		}
		// updateCamera resets the layer position every frame, so no restore needed
		if (s_left > 0.f) m_objectLayer->setPosition(m_objectLayer->getPosition() + s_off);
	}
};