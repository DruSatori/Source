/*
 * Copyright 2005, Haiku.
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 *		Axel Dörfler
 */
#ifndef _LINK_MESSAGE_H_
#define _LINK_MESSAGE_H_


#include <OS.h>
#include <SupportDefs.h>


static const int32 kLinkCode = '_PTL';

static const size_t kInitialBufferSize = 2048;
static const size_t kMaxBufferSize = 65536;
	// a single item of that size or more is sent in an area
static const size_t kMaxMessageSize = 4 * kMaxBufferSize;
	// the largest message the kernel accepts for a port

struct message_header {
	int32	size;
	uint32	code;
	uint32	flags;
};

static const uint32 kNeedsReply = 0x01;

// If items were sent in areas, the flags also contain the number of areas, and
// where in the message their IDs start. With this, the receiver can delete the
// areas of a message it didn't read. Only IDs that directly follow each other
// are covered. Older senders leave these bits 0, older receivers ignore them.
static const uint32 kAreaCountShift = 1;
static const uint32 kAreaCountMask = 0x7f;
static const uint32 kAreaOffsetShift = 8;

static const bigtime_t kLinkCheckInterval = 1000000;
	// how often to check whether the target of a link still exists while
	// waiting for it


/*!	Returns whether nobody will ever answer messages sent to \a port.
	app_server makes its clients the owner of the port an application sends its
	messages to, so that port survives app_server, and only \a team tells. The
	port is deleted then, so that nobody else waits for it in vain.
	\param team The team that reads from the port, or -1 if it owns the port.
*/
static inline bool
is_link_target_gone(port_id port, team_id team)
{
	port_info portInfo;
	if (get_port_info(port, &portInfo) != B_OK)
		return true;

	team_info teamInfo;
	if (team < 0 || get_team_info(team, &teamInfo) == B_OK)
		return false;

	delete_port(port);
	return true;
}

#endif	/* _LINK_MESSAGE_H_ */
