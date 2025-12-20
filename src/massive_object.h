#pragma once

#include <godot_cpp/classes/Node3D.hpp>
#include <deque>


const unsigned int MAX_M_OBJECTS = 100;

class MassiveObject : public godot::Node3D {
	GDCLASS(MassiveObject, godot::Node3D)

private:
	float mass;
	godot::Vector3 velocity;
	static std::deque<MassiveObject *> m_objs;

protected:
	static void _bind_methods();

public:
	MassiveObject::MassiveObject();
	MassiveObject::~MassiveObject();

	float getMass();
	void setMass(float new_mass);

	godot::Vector3 getVelocity();
	void setVelocity(godot::Vector3 new_vel);

	void _process(double delta) override;
};
