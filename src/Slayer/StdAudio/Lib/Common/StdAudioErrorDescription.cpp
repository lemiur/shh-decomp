#include "XMLHeader.h"
#include "StdAudioErrorDescription.h"
#include "../../StdAudioString.h"
#include "../../StdAudioFilter.h"

















// Gives the name of a status code and an English text about its likely cause. Codes that are missing here, such
// as SA_INFORMATION_PROCESSING_DELAYED, come out as "Unrecognized error". Always returns OK.
StdAudio::SA_ERROR StdAudio::StdAudioError::Describe(const SA_ERROR eErrorCode, StdAudioString& sErrorName, StdAudioString& sErrorDescription) // FUNCTION: SHH 0x10c38980
{

	switch (eErrorCode)
	{


	case SA_ERROR_OK:
		sErrorName.Set("SA_ERROR_OK");
		sErrorDescription.Set(" The function or command completed successfully. ");
		break;

	case SA_INFORMATION_PATCH_FULL:
		sErrorName.Set("SA_INFORMATION_PATCH_FULL");
		sErrorDescription.Set(" A patch was stuffed completely full of data -- no further buffers can be acquired from it until some data is taken out of it first. This may be merely a transient condition, if downstream processes are about to eat data out of this patch; however, if this condition persists, it may indicate that a downstream process is hanging or generally not consuming data fast enough. ");
		break;

	case SA_INFORMATION_NOT_ATTACHED:
		sErrorName.Set("SA_INFORMATION_NOT_ATTACHED");
		sErrorDescription.Set(" You tried to detach that process, but it wasn't attached in the first place. ");
		break;

	case SA_INFORMATION_NO_MORE_EVENTS:
		sErrorName.Set("SA_INFORMATION_NO_MORE_EVENTS");
		sErrorDescription.Set(" You already processed all the items in that event group -- don't bother querying it again until the next heartbeat. ");
		break;

	case SA_INFORMATION_IMPEDANCE_CHANGED:
		sErrorName.Set("SA_INFORMATION_IMPEDANCE_CHANGED");
		sErrorDescription.Set(" The format of the output of this process changed during the last heartbeat, and it's now incompatible with its downstream target. An example of this is a process that changes its output format because it's read the header of a compressed audio file that requires multichannel output. Most processes will attempt to connect themselves to the default output under these circumstances. To continue, reconnect this process to a compatible input. ");
		break;

	case SA_INFORMATION_OGG_END_OF_SOURCE:
		sErrorName.Set("SA_INFORMATION_OGG_END_OF_SOURCE");
		sErrorDescription.Set(" An Ogg Vorbis source file has completed playback normally. ");
		break;











	case SA_WARNING_NOT_LOCKED:
		sErrorName.Set("SA_WARNING_NOT_LOCKED");
		sErrorDescription.Set(" The item was not previously locked, but you tried to unlock it anyway. ");
		break;

	case SA_WARNING_NOT_IMPLEMENTED:
		sErrorName.Set("SA_WARNING_NOT_IMPLEMENTED");
		sErrorDescription.Set(" Sorry, we haven't written that functionality yet. But we're thinking about it, that's for dang sure. ");
		break;

	case SA_WARNING_NO_FREE_ITEMS:
		sErrorName.Set("SA_WARNING_NO_FREE_ITEMS");
		sErrorDescription.Set(" You tried to get a free item out of a group, but all the items in the group are currently in use. You can either create more of that kind of item or free up a few that are already in the group. ");
		break;

	case SA_WARNING_OGG_HOLE:
		sErrorName.Set("SA_WARNING_OGG_HOLE");
		sErrorDescription.Set(" The Ogg Vorbis decoder has detected what it thinks is a hole in a continuous data stream. This warning may be transient in case the Ogg Vorbis file is looping. ");
		break;

	case SA_WARNING_NOT_ATTACHED:
		sErrorName.Set("SA_WARNING_NOT_ATTACHED");
		sErrorDescription.Set(" You asked a StdAudioProcess to detach itself, but it wasn't connected in the first place. ");
		break;

	case SA_WARNING_KNOB_CLAMPED:
		sErrorName.Set("SA_WARNING_KNOB_CLAMPED");
		sErrorDescription.Set(" You tried to set a knob outside its legal range. As a result, the value of the knob was clamped. Verify that you're not overdriving the knob. ");
		break;

	case SA_WARNING_BAD_STEP:
		sErrorName.Set("SA_WARNING_BAD_STEP");
		sErrorDescription.Set(" The step value for a knob must be positive, else it won't slew correctly. ");
		break;

	case SA_WARNING_TOO_MANY_INPUTS:
		sErrorName.Set("SA_WARNING_TOO_MANY_INPUTS");
		sErrorDescription.Set(" There seems to be a non-sane number of processes writing into this patch. Perhaps you're not calling ReleaseInputBuffer() for every call to AcquireInputBuffer(). ");
		break;

	case SA_WARNING_TOO_MANY_OUTPUTS:
		sErrorName.Set("SA_WARNING_TOO_MANY_OUTPUTS");
		sErrorDescription.Set(" There seems to be a non-sane number of processes reading from this patch. Perhaps you're not calling ReleaseOutputBuffer() for every call to AcquireOutputBuffer(). ");
		break;

	case SA_WARNING_UNKNOWN_EVENT_TYPE:
		sErrorName.Set("SA_WARNING_UNKNOWN_EVENT_TYPE");
		sErrorDescription.Set(" What kind of event did you say that was? I don't recognize the m_Type of that StdAudioEvent. ");
		break;

	case SA_WARNING_DAC_REFUSED_SHUTDOWN:
		sErrorName.Set("SA_WARNING_DAC_REFUSED_SHUTDOWN");
		sErrorDescription.Set(" The operating system failed to shut down audio access cleanly. ");
		break;

	case SA_WARNING_EVENT_GROUP_BUSY:
		sErrorName.Set("SA_WARNING_EVENT_GROUP_BUSY");
		sErrorDescription.Set(" The event group for this process could not be locked. Dispatching events to this process will be delayed by at least one heartbeat. ");
		break;

	case SA_WARNING_ZOMBIE_PROCESS:
		sErrorName.Set("SA_WARNING_ZOMBIE_PROCESS");
		sErrorDescription.Set(" The process was requested to process a heartbeat, but the process is transitioning into a dead state. The heartbeat request will be silently ignored. ");
		break;

	case SA_WARNING_POSSESSIONS_ALREADY_CREATED:
		sErrorName.Set("SA_WARNING_POSSESSIONS_ALREADY_CREATED");
		sErrorDescription.Set(" You already created the possessions for that process; it's not necessary to create them again. ");
		break;

	case SA_ERROR_PATCH_EMPTY:
		sErrorName.Set("SA_ERROR_PATCH_EMPTY");
		sErrorDescription.Set(" A patch was queried for data, but we came up dry. If this is audio data, we're in for some hurting -- we're about to hear an audio glitch. However, if this is serialized XML or some other non real time data, we can probably not worry too much about this. Somebody upstream needs to start sending us more data -- we're thirsty! ");
		break;

	case SA_ERROR_OUT_OF_MEMORY:
		sErrorName.Set("SA_ERROR_OUT_OF_MEMORY");
		sErrorDescription.Set(" An out of memory condition was detected. Either increase the pool space allocated to this system or allocate fewer objects. ");
		break;

	case SA_ERROR_OUT_OF_RANGE:
		sErrorName.Set("SA_ERROR_OUT_OF_RANGE");
		sErrorDescription.Set(" The value you just passed in is too big or too small to be sane. ");
		break;

	case SA_ERROR_WRONG_BUFFER:
		sErrorName.Set("SA_ERROR_WRONG_BUFFER");
		sErrorDescription.Set(" The buffer pointer you just tried to release is different from the one you just locked! ");
		break;

	case SA_ERROR_BUFFER_TOO_BIG:
		sErrorName.Set("SA_ERROR_BUFFER_TOO_BIG");
		sErrorDescription.Set(" The buffer size you just requested is larger than the legal maximum. Try reducing the size of your request. ");
		break;

	case SA_ERROR_NULL_POINTER:
		sErrorName.Set("SA_ERROR_NULL_POINTER");
		sErrorDescription.Set(" You passed a pointer to that function which cannot reasonably be NULL. ");
		break;

	case SA_ERROR_CANNOT_ATTACH:
		sErrorName.Set("SA_ERROR_CANNOT_ATTACH");
		sErrorDescription.Set(" A StdAudioProcess could not match the impedance of the inputs, outputs or knobs that you tried to associate it with. Each StdAudioProcess has its own set of requirements to establish and maintain a valid attachment with other nearby processes and patches. Check the patch specifications and knob specifications for the process. ");
		break;

	case SA_ERROR_OUT_OF_TIME:
		sErrorName.Set("SA_ERROR_OUT_OF_TIME");
		sErrorDescription.Set(" The processing tasks allocated to this heartbeat cannot be completed within the given benchmark time period. Some processing tasks have been dropped and there are likely to be audio artifacts. Either reduce the number of operating objects or allocate more time to the StdAudio heartbeat functions. ");
		break;

	case SA_ERROR_CANNOT_LOCK:
		sErrorName.Set("SA_ERROR_CANNOT_LOCK");
		sErrorDescription.Set(" The item is currently in use and therefore the lock could not be acquired. If this lock is transient, go off and try to do other useful work for a while. ");
		break;

	case SA_ERROR_MISSED_A_HEARTBEAT:
		sErrorName.Set("SA_ERROR_MISSED_A_HEARTBEAT");
		sErrorDescription.Set(" The heartbeat function was called after the contract time. Skipping is likely to occur on the next audio frame. ");
		break;

	case SA_ERROR_GROUP_FULL:
		sErrorName.Set("SA_ERROR_GROUP_FULL");
		sErrorDescription.Set(" You're trying to add an extremely large number of items to this group. Are you sure that each of these things should really be an independent item? Most likely one of the composite object classes is what you really wanted to create. ");
		break;

	case SA_ERROR_GROUP_EMPTY:
		sErrorName.Set("SA_ERROR_GROUP_EMPTY");
		sErrorDescription.Set(" You were looking for an item inside this group, but the group is empty! ");
		break;

	case SA_ERROR_CHECKSUM_FAILED:
		sErrorName.Set("SA_ERROR_CHECKSUM_FAILED");
		sErrorDescription.Set(" The item failed a checksum check and may be corrupted. Try putting a breakpoint around the memory containing the object and see who's stomping on it, or see if it's changing as a part of natural program flow. ");
		break;

	case SA_ERROR_NOT_FOUND:
		sErrorName.Set("SA_ERROR_NOT_FOUND");
		sErrorDescription.Set(" The requested item could not be looked up. Is there another one you really wanted more? ");
		break;

	case SA_ERROR_EVENT_GROUP_FULL:
		sErrorName.Set("SA_ERROR_EVENT_GROUP_FULL");
		sErrorDescription.Set(" The event could not be enqueued into the process. Most likely, the process has stopped responding to event requests, or the group has been inadvertently bashed full of nonsense. If you think this is merely a transient error, wait a while and call the Heartbeat() function on the process that responded with this error. ");
		break;

	case SA_ERROR_EVENT_IN_USE:
		sErrorName.Set("SA_ERROR_EVENT_IN_USE");
		sErrorDescription.Set(" You can't engroup this event because it's still being used elsewhere. Create a different event, or wait until this one frees up. ");
		break;

	case SA_ERROR_OUT_OF_EVENTS:
		sErrorName.Set("SA_ERROR_OUT_OF_EVENTS");
		sErrorDescription.Set(" The event pool is exhausted -- you're probably playing too many sounds right now, or else the audio engine is not consuming the events fast enough for some reason. The event request you just made is going to be dropped. ");
		break;

	case SA_ERROR_OUT_OF_POOL:
		sErrorName.Set("SA_ERROR_OUT_OF_POOL");
		sErrorDescription.Set(" The pool that you're requesting a resource from is exhausted -- there are no more things. Either you should check why all things are in use or allocate some more to choose from. ");
		break;

	case SA_ERROR_SPEAKER_OUT_OF_BUFFERS:
		sErrorName.Set("SA_ERROR_SPEAKER_OUT_OF_BUFFERS");
		sErrorDescription.Set(" The speaker engine is out of internal buffers -- are they not being consumed fast enough? ");
		break;

	case SA_ERROR_INDEX_OUT_OF_BOUNDS:
		sErrorName.Set("SA_ERROR_INDEX_OUT_OF_BOUNDS");
		sErrorDescription.Set(" You just tried to get a pointer into a StdAudioBuffer that's outside the legal size of that buffer! Check the index value. ");
		break;






	case SA_ERROR_STREAM_CORRUPT:
		sErrorName.Set("SA_ERROR_STREAM_CORRUPT");
		sErrorDescription.Set(" A parse error was encountered in an incoming stream. Verify that the stream is correctly formatted. ");
		break;

	case SA_ERROR_INCORRECT_TYPE:
		sErrorName.Set("SA_ERROR_INCORRECT_TYPE");
		sErrorDescription.Set(" The type of the item that we found here doesn't make sense at this point in the program flow. What type of item is appropriate here? ");
		break;

	case SA_ERROR_NOT_AN_ITEM:
		sErrorName.Set("SA_ERROR_NOT_AN_ITEM");
		sErrorDescription.Set(" We were expecting to receive an item, but that was not a valid item identifier. ");
		break;

	case SA_ERROR_NOT_A_PROCESS:
		sErrorName.Set("SA_ERROR_NOT_A_PROCESS");
		sErrorDescription.Set(" That's not a process identifier. You can't play, pause or stop that thing. ");
		break;

	case SA_ERROR_NO_CONTEXT:
		sErrorName.Set("SA_ERROR_NO_CONTEXT");
		sErrorDescription.Set(" No context was ever associated with that item. Did you ever create a StdAudioContext structure before creating that item? ");
		break;

	case SA_ERROR_DAC_REFUSED_PACKET:
		sErrorName.Set("SA_ERROR_DAC_REFUSED_PACKET");
		sErrorDescription.Set(" The operating system has refused to play some data we sent to it. We're probably pretty screwed at this point -- you're not going to hear this packet. ");
		break;

	case SA_ERROR_DAC_REFUSED_START:
		sErrorName.Set("SA_ERROR_DAC_REFUSED_START");
		sErrorDescription.Set(" The operating system would not start to play data for us! ");
		break;

	case SA_ERROR_BUFFER_NOT_IN_USE:
		sErrorName.Set("SA_ERROR_BUFFER_NOT_IN_USE");
		sErrorDescription.Set(" The speaker engine tried to free a buffer that wasn't in use in the first place.");
		break;

	case SA_ERROR_ITEM_NOT_IN_USE:
		sErrorName.Set("SA_ERROR_ITEM_NOT_IN_USE");
		sErrorDescription.Set(" You tried to release a thing back to a pool, but the thing was never marked as allocated in the first place -- where did it come from? ");
		break;

	case SA_ERROR_UNKNOWN_LENGTH:
		sErrorName.Set("SA_ERROR_UNKNOWN_LENGTH");
		sErrorDescription.Set(" The length of that data source is currently unknown. If this is a memory-resident source, it probably doesn't exist, or it hasn't been correctly initialized. If this is a stream, it hasn't been opened yet, or it doesn't exist. ");
		break;

	case SA_ERROR_SERIALIZATION_FAILED:
		sErrorName.Set("SA_ERROR_SERIALIZATION_FAILED");
		sErrorDescription.Set(" We couldn't load or save that object. Does the file name exist? ");
		break;
	default:
		if (!IsError(eErrorCode))
		{
			sErrorName.Set("Not an error code; may be an item?");
			sErrorDescription.Set("Not an error code; may be an item?");
		}
		else
		{
			sErrorName.Set("Unrecognized error");
			sErrorDescription.Set("Unrecognized error");
		}
	}
	return SA_ERROR_OK;
}
