// src: protobuf CUserMsg_ParticleManager.UpdateParticle; the shipped callee 0x723500
// The body of SetParticleControl (0x723500) for the groups of its callers: it only reads the vector, and the shipped callers rely on that. It does not
// match (1361 B, here 746 B): the constructors of CMsgVector, of the particle message and of the recipient filter and the destructor of the message
// are calls in this link and expanded in the shipped code (inline limit), as in 0x725f60.
// Include server_particle_control_ent_body_ltcg.cpp (the message class) or a group with it first.

// server.dll:0x723500 (1361 B)
bool CGameParticleManager::SetParticleControl(int32_t nIndex, int32_t nControlPoint, const Vector& vecValue)
{
    CReliableBroadcastRecipientFilter filter;
    CUserMsg_ParticleManager_t msg;
    msg.set_type(GAME_PARTICLE_MANAGER_EVENT_UPDATE);
    msg.set_index(nIndex);
    msg.mutable_update_particle()->set_control_point(nControlPoint);
    msg.mutable_update_particle()->mutable_position()->set_x(vecValue.x);
    msg.mutable_update_particle()->mutable_position()->set_y(vecValue.y);
    msg.mutable_update_particle()->mutable_position()->set_z(vecValue.z);
    SendParticleManagerMessage(&filter, &msg);
    return true;
}
