import {chromium} from 'playwright';
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
const out=await page.evaluate(async()=>{
  const d=window.__kaoDiag,scene=d.scene;let coinTex=null,coinMat=null;
  scene.scene.traverse(o=>{if(!coinMat&&/^bonus-/.test(o.name)&&o.material?.map){coinMat=o.material;coinTex=o.material.map;}});
  const img=coinTex.image,w=img.width,h=img.height;
  // 1. Decoded image alpha (2D canvas)
  const c=document.createElement('canvas');c.width=w;c.height=h;const x=c.getContext('2d');x.drawImage(img,0,0);const id=x.getImageData(0,0,w,h).data;
  let a0=0,a255=0,other=0;for(let i=3;i<id.length;i+=4){if(id[i]===0)a0++;else if(id[i]===255)a255++;else other++;}
  // 2. Upload to a fresh WebGL2 texture (same flags as three: no premultiply, no flip) and read it back via an FBO
  const gc=document.createElement('canvas').getContext('webgl2'),t=gc.createTexture();gc.bindTexture(gc.TEXTURE_2D,t);
  gc.pixelStorei(gc.UNPACK_PREMULTIPLY_ALPHA_WEBGL,false);gc.pixelStorei(gc.UNPACK_FLIP_Y_WEBGL,false);
  gc.texImage2D(gc.TEXTURE_2D,0,gc.RGBA,gc.RGBA,gc.UNSIGNED_BYTE,img);
  const fb=gc.createFramebuffer();gc.bindFramebuffer(gc.FRAMEBUFFER,fb);gc.framebufferTexture2D(gc.FRAMEBUFFER,gc.COLOR_ATTACHMENT0,gc.TEXTURE_2D,t,0);
  const px=new Uint8Array(w*h*4);gc.readPixels(0,0,w,h,gc.RGBA,gc.UNSIGNED_BYTE,px);let g0=0,g255=0,go=0;for(let i=3;i<px.length;i+=4){if(px[i]===0)g0++;else if(px[i]===255)g255++;else go++;}
  // 3. Material/shader state
  const props=d.renderer.properties.get(coinMat),prog=props.currentProgram,uniforms=props.uniforms||{};
  const frag=prog?d.renderer.getContext().getShaderSource(prog.fragmentShader):null;
  return {image:{type:img.constructor.name,w,h,a0,a255,other},glUpload:{g0,g255,go},
    material:{type:coinMat.type,alphaTest:coinMat.alphaTest,transparent:coinMat.transparent,blending:coinMat.blending,keyedTex:coinTex.userData.nativeKeyedTexture,format:coinTex.format,premultiplyAlpha:coinTex.premultiplyAlpha,
      keyedUniforms:Object.fromEntries(Object.entries(uniforms).filter(([k])=>k.startsWith('kao')).map(([k,v])=>[k,v.value]))},
    fragHasKeyed:frag?frag.includes('kaoNativeKeyedEnabled'):null,fragSnippet:frag?frag.slice(frag.indexOf('kaoCoverage')-200,frag.indexOf('kaoCoverage')+900):null};
});
console.log(JSON.stringify(out,null,1));await browser.close().catch(()=>{});
