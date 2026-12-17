const input = document.getElementById('input-area');
const btn = document.getElementById('input-btn');

btn.addEventListener("click", () => {
    const res = Module.ccall("analyze", "string",["string"], [input.value]);
    const dict = JSON.parse(jsonStr);
    console.log(dict)
});