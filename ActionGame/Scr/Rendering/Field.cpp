#include"Field.h"
#include"Collision/Ray.h"
#include"Collision/Line.h"
#include"Collision/BoundingSpher.h"

Field::Field(GSuint octree, GSuint collider, GSuint skybox):
	octree_{ octree }, collider_{ collider }, skybox_{ skybox }
{
    octree_ = octree;
    collider_ = collider;
    skybox_ = skybox;
}

void Field::update(float delta_time)
{
}

// スカイボックスの描画
void Field::draw_skybox() const {
	gsDrawSkyboxCubemap(skybox_);
}

// フィールドの描画
void Field::draw_field() const {
	gsDrawOctree(octree_);
}

bool Field::collide(const Line& line, GSvector3* intersect, GSplane* plane) const
{
	return gsOctreeCollisionLine(
		gsGetOctree(collider_), &line.start, &line.end, intersect, plane) == GS_TRUE;
}

bool Field::collide(const Ray& ray, float max_distance, GSvector3* intersect, GSplane* plane) const
{
	// collision with ray
	Line line{
		ray.position,
		ray.position + (ray.direction.normalized() * max_distance) };
	return collide(line, intersect, plane);
}

bool Field::collide(const BoundingSphere& sphere, GSvector3* center) const
{
	// collision with sphere
	return gsOctreeCollisionSphere(
		gsGetOctree(collider_), &sphere.center, sphere.radius, center) == GS_TRUE;
}

void Field::SetHeight(GSvector3* _pos)
{
    if (_pos == nullptr)return;

    _pos->y = 16.0f;
    Line line_{ (*_pos),{_pos->x,-18.0f,_pos->z} };
    collide(line_, _pos);
}
