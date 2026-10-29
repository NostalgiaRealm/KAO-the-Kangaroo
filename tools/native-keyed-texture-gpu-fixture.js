import * as T from 'three';
import {configureNativeTexture} from '../src/native-texture.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {prepareNativeAdditiveMaterials,nativeAdditiveDiffuse} from '../src/native-additive.js';
import {OriginalScene} from '../src/scene.js';

/** Real production hooks, controlled sampler footprint and draw states.
 * Original driver pixels are not claimed. Expected endpoints come from the
 * recorded native key predicate, blend states and explicit PD009 correction. */
export async function runNativeKeyedTextureFixture(){
 const renderer=new T.WebGLRenderer({antialias:false,alpha:false,preserveDrawingBuffer:true});renderer.setSize(16,16,false);renderer.outputColorSpace=T.SRGBColorSpace;
 const gl=renderer.getContext(),debug=gl.getExtension('WEBGL_debug_renderer_info'),resources=[],own=x=>(resources.push(x),x),records=[];
 const texture=own(configureNativeTexture(new T.DataTexture(new Uint8Array([0,0,0,0,200,100,40,255]),2,1),{keyed:true}));
 texture.wrapS=texture.wrapT=T.ClampToEdgeWrapping;texture.needsUpdate=true;
 const point=own(texture.clone());point.magFilter=point.minFilter=T.NearestFilter;point.needsUpdate=true;
 const ordinary=own(texture.clone());ordinary.userData.nativeKeyedTexture=false;ordinary.needsUpdate=true;
 const bg=[20,30,40],rgb=[200,100,40],cards=document.createElement('div');cards.className='cards';document.body.append(cards);
 const standard=(map,mode,alpha=255)=>{const m=own(applyNativeColorModulation(new T.MeshBasicMaterial({map,alphaTest:.5,transparent:true,opacity:alpha/255,depthTest:false,depthWrite:false,fog:false})));
  m.blending=mode===0?T.NoBlending:T.CustomBlending;m.blendEquation=T.AddEquation;
  m.blendSrc=[T.OneFactor,T.OneFactor,T.SrcAlphaFactor,T.ZeroFactor][mode];m.blendDst=[T.ZeroFactor,T.OneFactor,T.OneMinusSrcAlphaFactor,T.SrcColorFactor][mode];return m;};
 function render(name,m,coverage,expected,{vertexAlpha,uv=[.25+.5*coverage,.5],tolerance=1}={}){
  const scene=new T.Scene(),camera=new T.OrthographicCamera(-1,1,1,-1,.1,10);camera.position.z=2;
  const geometry=new T.PlaneGeometry(2,2),uvs=geometry.getAttribute('uv');for(let i=0;i<uvs.count;i++)uvs.setXY(i,...uv);
  if(vertexAlpha!==undefined){m.vertexColors=true;geometry.setAttribute('color',new T.Float32BufferAttribute(Array.from({length:4},()=>[1,1,1,vertexAlpha/255]).flat(),4));}
  scene.add(new T.Mesh(geometry,m));prepareNativeAdditiveMaterials(scene);renderer.setClearColor(new T.Color().setRGB(...bg.map(x=>x/255),T.SRGBColorSpace),1);renderer.render(scene,camera);
  const pixel=new Uint8Array(4);gl.readPixels(8,8,1,1,gl.RGBA,gl.UNSIGNED_BYTE,pixel);const actual=[...pixel].slice(0,3),error=Math.max(...actual.map((x,i)=>Math.abs(x-expected[i])));
  records.push({name,coverage,sourceAlpha:m.opacity*255,vertexAlpha,actual,expected,tolerance,maxChannelDifference:error,passed:error<=tolerance});
  const card=document.createElement('div');card.className='card';const title=document.createElement('div');title.textContent=name;const canvas=document.createElement('canvas');canvas.width=canvas.height=16;canvas.getContext('2d').drawImage(renderer.domElement,0,0);card.append(title,canvas,document.createTextNode(actual.join(', ')));cards.append(card);geometry.dispose();
 }
 render('Opaque edge75% rejected',standard(texture,0),.75,bg);
 render('Opaque edge98% accepted',standard(texture,0),.98,rgb.map(x=>x*.98));
 render('Point key black rejected',standard(point,0),0,bg);
 render('Point nonkey full RGB',standard(point,0),1,rgb);
 render('Mode0 vertex alpha128 admits95%',standard(texture,0),.95,rgb.map(x=>x*.95),{vertexAlpha:128});
 render('Mode0 vertex alpha255 rejects95%',standard(texture,0),.95,bg,{vertexAlpha:255});
 render('Mode0 alpha8 exact key threshold',standard(point,0,8),0,[0,0,0]);
 render('Mode0 alpha9 rejects black key',standard(point,0,9),0,bg);
 render('Additive alpha128 still rejects95%',standard(texture,1,128),.95,bg);
 const additiveByte=nativeAdditiveDiffuse(0x80ffffff)&255;
 render('Additive nonkey retained',standard(texture,1,128),1,rgb.map((x,i)=>bg[i]+x*additiveByte/255));
 render('Corrected butterfly half fade',standard(texture,2,128),1,rgb.map((x,i)=>(x*128+bg[i]*127)/255));
 render('Corrected low fade stays visible',standard(texture,2,8),1,rgb.map((x,i)=>(x*8+bg[i]*247)/255));
 render('Faded edge95% remains a cutout',standard(texture,2,8),.95,bg);
 render('Faded edge98% keeps source alpha',standard(texture,2,128),.98,rgb.map((x,i)=>(x*.98*128+bg[i]*127)/255));
 render('Mode3 rejected edge leaves target',standard(texture,3),.75,bg);
 render('Mode3 ZERO/SRCCOLOR accepted edge',standard(texture,3),.98,rgb.map((x,i)=>bg[i]*x*.98/255));
 render('Unmarked texture retains prior75% cutoff',standard(ordinary,0),.75,rgb.map(x=>x*.75));
 const clone=own(applyNativeColorModulation(standard(texture,2,128).clone()));render('Cloned fade keeps new hook',clone,1,rgb.map((x,i)=>(x*128+bg[i]*127)/255));
 const owner={textures:new Map(),own,disposed:false},url='/assets/images/charact/motyl1/texture.bmp.keyed.png';
 const original=await OriginalScene.prototype.texture.call(owner,url);original.magFilter=original.minFilter=T.NearestFilter;original.needsUpdate=true;
 const canvas=document.createElement('canvas');canvas.width=original.image.width;canvas.height=original.image.height;const ctx=canvas.getContext('2d',{willReadFrequently:true});ctx.drawImage(original.image,0,0);const pixels=ctx.getImageData(0,0,canvas.width,canvas.height).data;
 let at=-1;for(let i=0;i<pixels.length;i+=4)if(pixels[i+3]===255&&Math.max(pixels[i],pixels[i+1],pixels[i+2])>150){at=i;break;}if(at<0)throw new Error('Original butterfly has no nonkey sample');
 const x=(at/4)%canvas.width,y=Math.floor(at/4/canvas.width),color=[...pixels.slice(at,at+3)];
 render('Actual butterfly texel at half fade',standard(original,2,128),1,color.map((v,i)=>(v*128+bg[i]*127)/255),{uv:[(x+.5)/canvas.width,1-(y+.5)/canvas.height]});
 const result={scope:'Isolated production WebGL material/key-mask checks; native state/composite evidence retained separately. No native butterfly raster/campaign parity claim.',records,originalArt:{url,pixel:[x,y],rgb:color,keyed:original.userData.nativeKeyedTexture},renderer:debug?gl.getParameter(debug.UNMASKED_RENDERER_WEBGL):null,passed:records.every(r=>r.passed)};
 for(const resource of resources)resource.dispose();renderer.dispose();return result;
}
