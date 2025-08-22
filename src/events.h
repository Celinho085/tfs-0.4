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

#ifndef __EVENTINTERFACE__
#define __EVENTINTERFACE__
#include "enums.h"

#include "baseevents.h"
#include "tile.h"

class Events
{
	public:
		struct EventsInfo {
			// Player
			int32_t playerOnGainExperience = -1;
		};

		Events();
		bool load();

		void executeGainExperience(Creature* creature, uint64_t& exp);

	protected:
		virtual LuaInterface& getInterface() {return m_interface;}
		LuaInterface m_interface;
		EventsInfo info;
};


#endif
