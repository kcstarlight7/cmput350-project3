#version 120

uniform vec2 resolution;
uniform sampler2D preBlurTexture;

void main() {

	float normalized = gl_FragCoord.y / resolution.y;
	vec4 color;
	int count = 0;
	for (int x = -5; x < 6; x++) {
		for (int y = -5; y < 6; y++) {
			vec2 normalizedCoord = vec2(x / resolution.x, y / resolution.y);
			color += texture2D(preBlurTexture, normalizedCoord + gl_TexCoord[0].xy);
			count++;
		}
	}
	color = color / count;
	color.a = 1;

	gl_FragColor = color;
}