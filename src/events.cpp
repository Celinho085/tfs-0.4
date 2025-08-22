////////////////////////////////////////////////////////////////////////
// OpenTibia - an opensource roleplaying game
////////////////////////////////////////////////////////////////////////
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
////////////////////////////////////////////////////////////////////////
#include "otpch.h"

#ifdef __DEBUG_LUASCRIPTS__
#include <sstream>
#endif

#include "events.h"
#include "tools.h"
#include "player.h"

Events::Events():
m_interface("Event Interface")
{
	m_interface.initState();
}

bool Events::load()
{
	xmlDocPtr doc = xmlParseFile("data/events/events.xml");
	if (!doc) {
		std::clog << "Error - Events::load - data/events/events.xml" << std::endl;
		return false;
	}

	info = {};

	xmlNodePtr root = xmlDocGetRootElement(doc);
	for (xmlNodePtr p = root->children; p; p = p->next)
	{
		std::string value, file;
		if (readXMLString(p, "enabled", value) && !booleanString(value))
			continue;

		if (readXMLString(p, "file", file)) {
			if (!m_interface.loadFile("data/events/scripts/" + asLowerCaseString(file) + ".lua"))
				std::clog << "[Warning - Events::Load] Cannot load script: " + asLowerCaseString(file) + ".lua" << std::endl;
		}

		if (readXMLString(p, "function", value)) {
			const int32_t event = m_interface.getEvent(value);

			if (file == "Player") {
				if(value == "onGainExperience")
					info.playerOnGainExperience = event;
				else
					std::clog << "[Warning - Events::load] Unknown player function: " << value << std::endl;
			}
			else
				std::cout << "[Warning - Events::load] Unknown file: " + asLowerCaseString(file) + ".lua" << std::endl;
		}
	}

	return true;
}

void Events::executeGainExperience(Creature* creature, uint64_t& exp)
{
	//onGainExperience(cid, exp)
	if (info.playerOnGainExperience == -1) {
		return;
	}

	if(m_interface.reserveEnv())
	{
		ScriptEnviroment* env = m_interface.getEnv();
		
		env->setScriptId(info.playerOnGainExperience, &m_interface);
		env->setRealPos(creature->getPosition());

		lua_State* L = m_interface.getState();

		m_interface.pushFunction(info.playerOnGainExperience);
		lua_pushnumber(L, env->addThing(creature));
		lua_pushnumber(L, exp);
		
		if (m_interface.protectedCall(L, 2, 1) != 0) {
			LuaInterface::error(NULL, LuaInterface::popString(L));
		}
		else {
			exp = LuaInterface::popNumber(L);
		}

		m_interface.releaseEnv();
	}
	else
		std::clog << "[Error - Events::executeGainExperience] Call stack overflow." << std::endl;
}