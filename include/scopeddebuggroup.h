#ifndef SCOPED_DEBUG_GROUP_H
#define SCOPED_DEBUG_GROUP_H

#include "glad/glad.h"

class ScopedDebugGroup {
public:
	ScopedDebugGroup(const char* message) {
		glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 0, -1, message);
	}
	~ScopedDebugGroup() {
		glPopDebugGroup();
	}
};

#endif