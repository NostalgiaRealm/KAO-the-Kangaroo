import {LinearFilter,NoColorSpace,RepeatWrapping,ShaderChunk} from 'three';

/** rdx6f10006be0 creates one image level;100054f0 initializes linear sampling.
 * Keep full source RGB bytes. Decode only after component interpolation, in
 * the material shader, instead of asking the GPU to filter an sRGB image. */
export function configureNativeTexture(texture,{keyed=false}={}){
 texture.colorSpace=NoColorSpace;
 texture.wrapS=texture.wrapT=RepeatWrapping;
 texture.magFilter=texture.minFilter=LinearFilter;
 texture.generateMipmaps=false;
 texture.userData.nativeTextureBytes=true;
 texture.userData.nativeKeyedTexture=!!keyed;
 return texture;
}

export const isNativeByteTexture=texture=>texture?.userData.nativeTextureBytes===true;

// Preserve Three's material-color/alpha rules and the existing byte-diffuse
// modulation hook: its input still receives a linear sample, but decoding now
// happens AFTER raw RGB filtering. Non-native maps keep Three's normal path.
export const NATIVE_TEXTURE_MAP_FRAGMENT=ShaderChunk.map_fragment.replace(
 'vec4 sampledDiffuseColor = texture2D( map, vMapUv );',
 'vec4 sampledDiffuseColor = sRGBTransferEOTF( texture2D( map, vMapUv ) );'
);
