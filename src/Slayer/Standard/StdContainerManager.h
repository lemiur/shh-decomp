#ifndef STDCONTAINERMANAGER_H
#define STDCONTAINERMANAGER_H

struct TStdContainerManaged {
	enum EManagedFlags {
		MANAGED_None = 0,
		MANAGED_Registered = 1,
		MANAGED_UnRegistered = 2,
		MANAGED_Ignore = 4,
		MANAGED_ResetCallbackIssued = 8,
	}; // sizeof 0x4
	virtual void SetManagedFlags(unsigned short); // vtbl slot 0
	unsigned short GetManagedFlags();
protected:
	TStdContainerManaged(); // stdcontainermanager.cpp:18
	virtual ~TStdContainerManaged(); // vtbl slot 1, stdcontainermanager.cpp:23
	virtual void OnHeapSwitch() = 0; // vtbl slot 2
	virtual void OnHeapReset() = 0; // vtbl slot 3
	virtual void OnHeapResetComplete(); // vtbl slot 4
	void Test(); // stdcontainermanager.cpp:65
	void Managed_Register(); // stdcontainermanager.cpp:28
	void Managed_UnRegister(); // stdcontainermanager.cpp:50
	unsigned short m_eManagedFlags; /* +0x004 */
}; // sizeof 0x8

#endif
