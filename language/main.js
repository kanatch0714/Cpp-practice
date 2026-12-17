const input = document.getElementById('input-area');
const btn = document.getElementById('input-btn');
const output = document.getElementById('output-area')

btn.addEventListener("click", () => {
    output.textContent = ""
    const res = Module.ccall("analyze", "string",["string"], [input.value]);
    output.textContent = res;
});