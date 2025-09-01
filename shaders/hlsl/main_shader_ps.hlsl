sampler texture_samplers[4] : register(s0);
Texture2D<float4> textures[16] : register(t0);

cbuffer view : register(b0, space1) {
	float4x4 view_projection;
};

cbuffer material : register(b1) {
	float ambient_reflection;
	float specular_strength;
	float shinyness; 
	float material_pad0;

	int albedo_texture_index;
	int sampler_index;
}

cbuffer light : register(b2) {
	float3 direction; 
	float intensity;

	float3 color; 
	float light_pad0;

	float3 camera_position; 
	float light_pad1;
}

struct PSInput {
	float4 position: SV_POSITION;
	float2 uv : TEXCOORD;
	float3 normal : NORMAL;
};

float4 PSMain(PSInput input) : SV_TARGET {
	float3 normal = normalize(input.normal);
	float3 light_direction = -normalize(direction);
	float3 view_direction = normalize(camera_position - input.position.rgb);

	float3 reflected = reflect(-light_direction, normal);

	float3 albedo = textures[albedo_texture_index].Sample(texture_samplers[sampler_index], input.uv).rgb;
	float3 ambient = ambient_reflection * albedo;
	
	float3 diff = saturate(dot(normal, light_direction));
	float3 diffuse = diff * color * albedo * intensity;

	float spec = pow(saturate(dot(reflected, view_direction)), shinyness);
	float3 specular = specular_strength * spec * color * intensity;

	float3 output = ambient + diffuse + specular;

	return float4(saturate(output), 1.0);
}
