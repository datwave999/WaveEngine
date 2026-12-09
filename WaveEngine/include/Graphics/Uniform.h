#pragma once

namespace Wave {

enum class Uniform {  
	model,        
	view,         
	projection,  
	normalMatrix,
	materialDiffuse,
	materialSpecular,
	cameraPos,

	NUM_UNIFORMS  
};

} // namespace Wave
