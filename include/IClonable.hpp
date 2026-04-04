#ifndef ICLONABLE_HPP
#define ICLONABLE_HPP

namespace stackixx {
	class IClonable {
	public:
		virtual ~IClonable() = default;
		virtual IClonable* clone() = 0;
	};
}

#endif // ICLONABLE_HPP
