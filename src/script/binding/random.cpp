/*
 *  illarionserver - server for the game Illarion
 *  Copyright 2011 Illarion e.V.
 *
 *  This file is part of illarionserver.
 *
 *  illarionserver is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Affero General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  illarionserver is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Affero General Public License for more details.
 *
 *  You should have received a copy of the GNU Affero General Public License
 *  along with illarionserver.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "Random.hpp"
#include <boost/function.hpp>

#include "script/binding/binding.hpp"

namespace binding {

auto random() -> Binding<Random> {
    luabind::class_<Random> cls("Random");
    auto uniform_fn = [](double a, double b) { return Random::uniform(a, b); };
    boost::function<double(double, double)> uniform_fn_boost(uniform_fn);
    cls.def("uniform", uniform_fn_boost);
    cls.def("normal", &Random::normal);
    return cls;
}

} // namespace binding
