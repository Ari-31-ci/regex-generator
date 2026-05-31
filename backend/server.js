const express = require("express");
const { exec } = require("child_process");

const app = express();
app.use(express.json());
const path = require("path");
app.use(express.static(path.join(__dirname, "../frontend")));

app.post("/generate", (req, res) => {
    const { states, transitions, start, finals } = req.body;

    let input = "";
    input += states + " ";
    input += transitions.length + " ";

    transitions.forEach(t => {
        input += `${t.from} ${t.symbol} ${t.to} `;
    });

    input += start + " ";
    input += finals.length + " ";
    finals.forEach(f => input += f + " ");

    const { spawn } = require("child_process");

const process = spawn("regexgen.exe");

process.stdin.write(input);
process.stdin.end();

let output = "";

process.stdout.on("data", (data) => {
    output += data.toString();
});

process.on("close", () => {
    res.send(output.trim());
});
});

app.listen(3000, () => console.log("Server running on http://localhost:3000"));