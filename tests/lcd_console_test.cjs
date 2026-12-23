const assert = require("node:assert/strict");
const vm = require("node:vm");
const html = require("node:fs").readFileSync("firmware/cyd/lcd_console.html","utf8");
const elements = Object.fromEntries([...html.matchAll(/id="(\w+)"/g)].map(m=>[m[1],{}]));
const options = [];
elements.slot.add = opt => {options.push(opt);elements.slot.length = options.length};
let request;
const page = {
  document:{getElementById:id=>elements[id],querySelectorAll:()=>[]},
  location:{hash:"#test-token"},history:{replaceState(){}},
  Option:function(text,value){this.text=text;this.value=value},
  fetch:async (url,init)=>{
    assert.equal(init.headers.Authorization,"test-token");
    request=JSON.parse(init.body);
    return {status:200,json:async()=>({ok:true,seat:2,phase:1,card:1,bank:1,tribe:4,
      artReady:1,artRunning:7,artSelected:8,artPending:1,artFormat:1,signal:-56,imu:106,saveOK:1,bright:80,dim:0,idle:30,ota:1,catalog:[["boss","Goblin"]]})};
  }
};
(async()=>{
  await vm.runInNewContext(html.split("<script>")[1].split("</script>")[0], page);
  assert.equal(request.action,"status");
  assert.match(elements.device.textContent,/Cat/);
  assert.match(elements.state.textContent,/Journey/);
  assert.equal(elements.bank.textContent,"Update A");
  assert.equal(options.length,1);
  elements.bright.value=40;
  await page.run("power");
  assert.equal(request.bright,40);
  await page.run("wake");
  assert.equal(request.action,"wake");
  page.confirm=()=>true;
  page.FileReader=class {
    readAsDataURL(){this.result="data:application/octet-stream;base64,R1ZBMQ==";this.onload()}
  };
  elements.art.files=[{size:512}];
  await page.run("art");
  assert.equal(request.action,"art");
  assert.equal(request.art,"R1ZBMQ==");
  assert.match(elements.artState.textContent,/Running 7.*Selected 8.*Restart/);
  await page.run("rollback");
  assert.equal(request.action,"rollback");
  console.log("Console control simulation passed");
})();

