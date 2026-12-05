#ifndef SHV_CONTROLLERREMAP_H
#define SHV_CONTROLLERREMAP_H

#include "IEntity.h"

struct TInputStream;

struct TSilentHillControllerBinding
{
	void Create(unsigned char command, unsigned char stream, unsigned char device, unsigned char deviceID,
		unsigned char object, unsigned char binding);
	bool Serialize(TArchive& arch);
	void ClearBinding();
	void UpdateBinding(unsigned char device, unsigned char deviceID, unsigned char object, unsigned char binding);

	unsigned char GetCommand() const { return m_command; }
	unsigned char GetStream() const { return m_stream; }
	unsigned char GetCurrentDevice() const { return m_currentDevice; }
	unsigned char GetCurrentDeviceID() const { return m_currentDeviceID; }
	unsigned char GetCurrentObject() const { return m_currentObject; }
	unsigned char GetCurrentBinding() const { return m_currentBinding; }
	unsigned char GetDefaultDevice() const { return m_defaultDevice; }
	unsigned char GetDefaultDeviceID() const { return m_defaultDeviceID; }
	unsigned char GetDefaultObject() const { return m_defaultObject; }
	unsigned char GetDefaultBinding() const { return m_defaultBinding; }
	unsigned char GetPreviousDevice() const { return m_previousDevice; }
	unsigned char GetPreviousDeviceID() const { return m_previousDeviceID; }
	unsigned char GetPreviousObject() const { return m_previousObject; }
	unsigned char GetPreviousBinding() const { return m_previousBinding; }

private:
	// The PC binding records the input stream and all four fields of TCommandBinding::input.
	unsigned char m_command;
	unsigned char m_stream;
	unsigned char m_currentDevice;
	unsigned char m_previousDevice;
	unsigned char m_defaultDevice;
	unsigned char m_currentDeviceID;
	unsigned char m_previousDeviceID;
	unsigned char m_defaultDeviceID;
	unsigned char m_currentObject;
	unsigned char m_previousObject;
	unsigned char m_defaultObject;
	unsigned char m_defaultBinding;
	unsigned char m_currentBinding;
	unsigned char m_previousBinding;
};

struct ISilentHillControllerRemapManager : public IEntity
{
	INSTANCE_DECLARE(ISilentHillControllerRemapManager, IEntity, false)

	ISilentHillControllerRemapManager();
	virtual bool SerializePersistentData(TArchive& arch);
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Object_Remove();

	void RemapCommand(unsigned char stream, unsigned char command, unsigned char device,
		unsigned char deviceID, unsigned char object, unsigned char binding);
	void ResetAllCommandsToDefault();
	void ResetCommandToDefault(unsigned char command);
	void UpdateManager();
	unsigned char FindCommandWithBinding(unsigned char device,
		unsigned char deviceID, unsigned char object, unsigned char binding) const;
	unsigned char GetCommandFromString(const TString& commandString) const;
	unsigned char GetCurrentBinding(unsigned char stream, unsigned char command, unsigned char& device,
		unsigned char& deviceID, unsigned char& object) const;
	unsigned char GetDefaultBinding(unsigned char command, unsigned char& device, unsigned char& deviceID,
		unsigned char& object) const;
	bool AreAllCommandsMapped() const;
	bool IsStickCommand(unsigned char command) const;
	const char* GetIconFileNameFromCommand(unsigned char command, bool bStruggleIcon) const;

protected:
	void CreateBindingList();
	void CreateBindingByCommand(unsigned char command, unsigned char stream);
	unsigned char GetInputStreamID() const;
	TInputStream* GetInputStream() const;

private:
	TArray<TSilentHillControllerBinding> m_dBindingList;
};

#endif
