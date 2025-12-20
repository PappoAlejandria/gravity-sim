#include "massive_object.h"
#include <cmath>
#include <cassert>

std::deque<MassiveObject *> MassiveObject::m_objs;

void MassiveObject::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("getMass"), &MassiveObject::getMass);
	godot::ClassDB::bind_method(godot::D_METHOD("setMass", "new_mass"), &MassiveObject::setMass);
	godot::ClassDB::bind_method(godot::D_METHOD("getVelocity"), &MassiveObject::getVelocity);
	godot::ClassDB::bind_method(godot::D_METHOD("setVelocity", "new_vel"), &MassiveObject::setVelocity);

	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::FLOAT, "mass"), "setMass", "getMass");
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::VECTOR3, "velocity"), "setVelocity", "getVelocity");
}


MassiveObject::MassiveObject(){
	// Add to list of massive objects for gravity handling
	if (m_objs.size() > MAX_M_OBJECTS) {
		memdelete(m_objs.front());
		m_objs.pop_front();
	}
	m_objs.push_back(this);

	// 
}

MassiveObject::~MassiveObject() {
	
}

float MassiveObject::getMass() {
	return mass;
}

void MassiveObject::setMass(float new_mass) {
	mass = new_mass;
	float new_scale = std::sqrt(mass);
	this->set_scale(godot::Vector3(new_scale, new_scale, new_scale));
}

godot::Vector3 MassiveObject::getVelocity() {
	return velocity;
}

void MassiveObject::setVelocity(godot::Vector3 new_vel) {
	velocity = new_vel;
}


void MassiveObject::_process(double delta) {
	float distance = 0.0;
	godot::Vector3 current_pos;
	current_pos = this->get_position();
	this->set_position(current_pos + delta * velocity);
	//for (std::deque<MassiveObject *>::iterator it = m_objs.begin(); it != m_objs.end(); it++) {
	//	current_pos = &it->get_position();
	//	*it->set_position(current_pos + delta * velocity);
	//}
}
