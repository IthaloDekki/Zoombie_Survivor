#include "Component.h"
#include "Vec2.h"


class Bullet : public Component {
    public:
        Bullet(
            GameObject& associated,
            float angle,
            float speed,
            int damage,
            float maxDistance,
            bool targetsPlayer = false
        );

        void Update(float dt);
        void Render();
        int GetDamage();
        void NotifyCollision(GameObject& other) override;
        bool targetsPlayer;
        void Start() override;

    private:
        Vec2 speed;
        float distanceLeft;
        int damage;        
};