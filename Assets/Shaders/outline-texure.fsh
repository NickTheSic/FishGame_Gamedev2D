	in vec2 v_uv;

	out vec4 out_color;

	uniform vec4 uniform_color;
	uniform sampler2D uniform_texture;
	uniform vec3 uniform_outlineColor;
	uniform vec2 uniform_inverseSize;
	uniform float uniform_outlineSize;
	uniform float uniform_step;

	#define ALPHA_VALUE_BORDER 0.5

	void main() 
	{
		float alpha = 0.0;
		bool allin = true;
		for( float ix = -uniform_outlineSize * 0.5f; ix < uniform_outlineSize * 0.5f; ix += uniform_step )
		{
			for( float iy = -uniform_outlineSize * 0.5f; iy < uniform_outlineSize * 0.5f; iy += uniform_step )
			{
				float newAlpha = texture2D(uniform_texture, v_uv + vec2(ix, iy) * uniform_inverseSize).a;
			  
				allin = allin && newAlpha > ALPHA_VALUE_BORDER;
				if (newAlpha > ALPHA_VALUE_BORDER && newAlpha >= alpha)
				{
					alpha = newAlpha;
				}
			}
		}
		if (allin)
		{
			out_color = texture2D(uniform_texture, v_uv) * uniform_color;
		}
		else
		{
			out_color = vec4(uniform_outlineColor,alpha);
		}
	}