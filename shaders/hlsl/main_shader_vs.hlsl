cbuffer view : register(b0, space1) {
	float4x4 view_projection;
};

cbuffer model : register(b0, space2) {
	float4x4 model_mat;
};

struct VSInput {
	float3 position: POSITION;
	float2 uv : TEXCOORD;
	float3 normal : NORMAL;
};

struct VSOutput {
	float4 position :  SV_POSITION;
	float2 uv : TEXCOORD;
	float3 normal : NORMAL;
};

VSOutput VSMain(VSInput input) {
	VSOutput result;

	float4 world_pos = mul(float4(input.position, 1.0), model_mat);
    	result.position = mul(world_pos, view_projection);
	
	result.uv = input.uv;
	result.normal = input.normal;

	return result;
}
