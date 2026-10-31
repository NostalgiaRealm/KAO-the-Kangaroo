/**PD123/PD127: per-tick copies of records holding only numbers, strings, booleans,
 * null and nested plain arrays/objects; undefined fields stay undefined.*/
export const clonePlain=value=>{
 if(Array.isArray(value))return value.map(clonePlain);
 if(value&&typeof value==='object'){const copy={};for(const key of Object.keys(value))copy[key]=clonePlain(value[key]);return copy;}
 return value;
};
