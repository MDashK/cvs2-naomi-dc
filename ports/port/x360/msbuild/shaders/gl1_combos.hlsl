// gl1_combos.hlsl - made by tools/x360/gen_combos.py from gl1_combos.txt: one pixel shader for each texture
// environment rd_gl1 sets, doing only that combination's arithmetic (gl1.hlsl's general shader does any).

struct VSOut {
    float4 pos : POSITION;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float4 col : COLOR0;
};

sampler2D tex0 : register(s0);
sampler2D tex1 : register(s1);
sampler2D tex2 : register(s2);
float4 kreg[48] : register(c0);     // a unit's constant at 16 * unit + 12, as gl1.hlsl has it

// MOD:Tc,Pc/REP:Ta - -
float4 ps0(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float3 rgb = t.rgb * i.col.rgb;
        float a = t.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/MOD:Ta,Pa - -
float4 ps1(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float3 rgb = t.rgb * i.col.rgb;
        float a = t.a * i.col.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// - - -
float4 ps2(VSOut i) : COLOR {
    float4 c = i.col;
    return c;
}

// MOD:Tc,Pc/REP:Ka - -
float4 ps3(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float4 k = kreg[12];
        float3 rgb = t.rgb * i.col.rgb;
        float a = k.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/MOD:Ka,Pa - -
float4 ps4(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float4 k = kreg[12];
        float3 rgb = t.rgb * i.col.rgb;
        float a = k.a * i.col.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/REP:Ka - INT:Kc,Vc,Pa/REP:Ka
float4 ps5(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float4 k = kreg[12];
        float3 rgb = t.rgb * i.col.rgb;
        float a = k.a;
        c = saturate(float4(rgb, a));
    }
    {
        float4 k = kreg[44];
        float3 rgb = lerp(c.rgb, k.rgb, i.col.aaa);
        float a = k.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/REP:Ta - INT:Kc,Vc,Ka/REP:Va
float4 ps6(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float3 rgb = t.rgb * i.col.rgb;
        float a = t.a;
        c = saturate(float4(rgb, a));
    }
    {
        float4 k = kreg[44];
        float3 rgb = lerp(c.rgb, k.rgb, k.aaa);
        float a = c.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/MOD:Ka,Pa - INT:Kc,Vc,Ka/REP:Va
float4 ps7(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float4 k = kreg[12];
        float3 rgb = t.rgb * i.col.rgb;
        float a = k.a * i.col.a;
        c = saturate(float4(rgb, a));
    }
    {
        float4 k = kreg[44];
        float3 rgb = lerp(c.rgb, k.rgb, k.aaa);
        float a = c.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/MOD:Ta,Pa - INT:Kc,Vc,Ka/REP:Va
float4 ps8(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float3 rgb = t.rgb * i.col.rgb;
        float a = t.a * i.col.a;
        c = saturate(float4(rgb, a));
    }
    {
        float4 k = kreg[44];
        float3 rgb = lerp(c.rgb, k.rgb, k.aaa);
        float a = c.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}

// MOD:Tc,Pc/REP:Ka - INT:Kc,Vc,Ka/REP:Va
float4 ps9(VSOut i) : COLOR {
    float4 c = i.col;
    {
        float4 t = tex2D(tex0, i.uv0);
        float4 k = kreg[12];
        float3 rgb = t.rgb * i.col.rgb;
        float a = k.a;
        c = saturate(float4(rgb, a));
    }
    {
        float4 k = kreg[44];
        float3 rgb = lerp(c.rgb, k.rgb, k.aaa);
        float a = c.a;
        c = saturate(float4(rgb, a));
    }
    return c;
}
