precision mediump float;

uniform sampler2D uTex;

varying vec2 vUV;

void main()
{
  gl_FragColor = texture2D(uTex, vUV);
}

