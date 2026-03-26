#ifndef LINE_HPP
#define LINE_HPP
#include "GUIElement.hpp"

class Screen;

class Line : public GUIElement
{
	public:
    		Line(const ivec2& start, const ivec2& end, const ivec3& color);
			void Draw(Screen& screen, const vec2& offset) const override;
    		const ivec2& getStart() const;
    		const ivec2& getEnd()   const;
			const ivec3& getColor() const;
	private:
    		ivec2 start;
    		ivec2 end;
			ivec3 color;

};
#endif
