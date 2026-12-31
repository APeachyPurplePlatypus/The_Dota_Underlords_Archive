// src: client.dll:0x697e40
void CDACEventDefinition::GetUnderlords(CUtlVector<UnderlordID_t>* pUnderlords) const {
    pUnderlords->RemoveAll();
    pUnderlords->EnsureCapacity(m_mapUnderlords.Count());
    FOR_EACH_MAP_FAST(m_mapUnderlords, i) {
        pUnderlords->AddToTail(m_mapUnderlords.Key(i));
    }
}
