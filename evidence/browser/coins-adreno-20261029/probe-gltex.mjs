import {chromium} from 'playwright';
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
const out=await page.evaluate(()=>{const d=window.__kaoDiag,r=d.renderer,gl=r.getContext();const results=[];
  const seen=new Set();d.scene.scene.traverse(o=>{if(/^bonus-/.test(o.name)&&o.material?.map&&!seen.has(o.material.map)){seen.add(o.material.map);}});
  for(const tex of seen){const p=r.properties.get(tex),glt=p.__webglTexture;if(!glt){results.push({uploaded:false});continue;}
    const fb=gl.createFramebuffer(),prev=gl.getParameter(gl.FRAMEBUFFER_BINDING);gl.bindFramebuffer(gl.FRAMEBUFFER,fb);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,glt,0);
    const status=gl.checkFramebufferStatus(gl.FRAMEBUFFER),w=tex.image.width,h=tex.image.height,px=new Uint8Array(w*h*4);gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_BYTE,px);
    gl.bindFramebuffer(gl.FRAMEBUFFER,prev);gl.deleteFramebuffer(fb);let a0=0,a255=0,o=0;for(let i=3;i<px.length;i+=4){if(px[i]===0)a0++;else if(px[i]===255)a255++;else o++;}
    results.push({uploaded:true,status,a0,a255,other:o,first:[...px.slice(0,8)],version:tex.version,format:tex.format,internal:tex.internalFormat,mip:tex.generateMipmaps,colorSpace:tex.colorSpace});}
  return results.slice(0,4);});
console.log(JSON.stringify(out,null,1));await browser.close().catch(()=>{});
