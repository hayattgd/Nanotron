local frame = 0

function _update()
	frame = frame + 5
	poke(frame, frame * 20)
	poke(frame + 1, frame * 4)
	poke(frame + 2, frame * 11)
	poke(frame + 3, frame * 7)
	poke(frame + 4, frame * 29)
end
