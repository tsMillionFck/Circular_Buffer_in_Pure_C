---


---

<h1 id="circular-buffer-implementation-using-pure-c">Circular Buffer Implementation Using Pure C</h1>
<p><em>A FIFO Circular Buffer in C build using Pointers Arithmetic, Logic and Modular Project Structure</em></p>
<p>Hi, It’s Tarun. My goal is to become a self-taught embedded system engineer. My Motto is that If you want to learn something, you don’t always need someone to guide you just need to find how to learn it yourself. I created this project for the following reasons:</p>
<ul>
<li>Mastering C &amp; Pointers: To Test how  comfortable I using pure C and it’s special Power-Pointer Arithmetics-instead of standard array indices.</li>
<li>Embedded System Relevance: To build a foundation data structure commonly used in Embedded Systems.</li>
<li>Self-Relience: To challenge myself to design, implement, and debug a complete project from memory without copying code from the internet.</li>
</ul>
<h2 id="what-is-circular-buffer">What is Circular Buffer?</h2>
<p><em>To better understand Circular Buffer, I first needed to understand what a regular buffer is.</em></p>
<p><strong>What is Buffer</strong><br>
Buffer is a reserved memory in RAM acting as temporary waiting room for data moving from on point to another. Instead of system bus making tiny trips- or trying to hold everything at once - buffer  move data in manageable chunks to smooth out the speed difference.</p>
<p>It consist act as a medium between two endpoints.</p>
<ul>
<li>Source: What the data orginates or comes from (e.g Sensors or keyboard)</li>
<li>Destination: Were the Data ends up to be processes (e.g the CPU or a file)</li>
</ul>
<p>Often, the speed at which data arrives does not match the speed at which the destination can process it. A buffer absorb that difference so no data gets dropped which the receiver catches up.</p>
<p><em>After understanding what regular buffer is now it’s time to explore Circular Buffer.</em></p>
<p><strong>Circular Buffer</strong><br>
A <strong>Circular buffer</strong>(also known as <strong>Ring Buffer</strong> or <strong>Cyclic Buffer</strong> is a FIFO (First-In, First-Out) data-structure that uses a single, fixed size buffer (Contiguous array) as if its two ends were connected (Visually, it forms a Ring structure but in physical RAM it remains linear block of memory where the end are connect on to each other using simple logic,)</p>
<p><strong>Circular Buffer Mechanics</strong><br>
To Implement a Circular Buffer using Pointer, You need four core components:</p>
<pre><code>typedef  struct { 

uint8_t  *buffer;//Buffer Start
uint8_t  *buffer_end;//Buffer Capacity
uint8_t  *start;//Read Pointer
uint8_t  *end;//Write Pointer

} CircularBuffer;
</code></pre>
<ul>
<li>
<p><strong>Buffer starts (Buffer)</strong>: A Pointer to the first memory address of allocated memory that is capable of holding data.</p>
</li>
<li>
<p><strong>Buffer Capacity (it’s Length)</strong>: The total length of the buffer, In case of  Pointers defining the end memory address of the buffer using (buffer + size) .<br>
-**Write Pointer (End): ** Tracks the next memory address where the incoming data will be written</p>
</li>
<li>
<p><strong>Read Pointer (Start)</strong> : Track the oldest unread memory from which data will be read next.</p>
</li>
</ul>
<p><strong>Edge Case &amp; State Detection</strong></p>
<p>The Circular buffer is initialized with both pointer (End &amp; Start) point to the base address of the buffer. (cb-&gt;start = cb-&gt;buffer &amp;&amp; cb-&gt;end = cb-&gt;buffer)/</p>
<pre><code>bool  isFull(const  CircularBuffer  *cb);//Using Const cause I am only reading the data.
bool  isEmpty(const  CircularBuffer  *cb);
</code></pre>
<ul>
<li>
<p><strong>Buffer Empty (IsEmpty)</strong>: To check if the buffer is empty, I check both the Start (cb-&gt;start) and End (cb-&gt;end) are pointing to the same memory address in the buffer (cb-&gt;start == cb-&gt;end). If they match, there is no unread data left or data has not been written yet.</p>
</li>
<li>
<p><strong>Buffer Full (isFull)</strong>: To check if the Buffer is Full, I check whether next the memory location (uint8_t *next = cb-&gt;end + 1, wrapped around the buffer, if it’s pointing the buffer_end) after the Writing Pointer is the same as the read Pointer (cb-&gt;start) memory address. If it’s dues their is no space to write data, (leaving one open slot so end never collides with the start and gets confuse with buffer being empty)</p>
</li>
</ul>
<p><strong>Time Complexity</strong><br>
<em>Note: I haven’t formally studied Data Structures and Algorithms (DSA) yet—I built this project first to sharpen my core C programming and pointer skills. Because of that, I am skipping a formal algorithmic breakdown, though intuitively every operation (<code>push</code>,  <code>pop</code>,  <code>isFull</code>,  <code>isEmpty</code>) reads or updates a direct memory pointer in a single step, making it  <strong>(O(1))  (constant time)</strong>.</em></p>
<h2 id="architecture--design-decision">Architecture &amp; Design Decision</h2>
<ul>
<li><strong>The Setup</strong><br>
Instead of using Standard array indexing (buffer[index]) and modulo division (%), this implementation is designed around raw pointers arithmetic and zero dynamic allocation - the two principle widely used in embedded C programming.</li>
</ul>
<p>Circular Buffer structure is declared with variable name cb and is separated from the actual data storage (uint8_t array[SIZE]). The cb struct only holds four lightweight tracking pointers (buffer, buffer_end, start and end). while the caller passes the pre-allocated static uint8_t array during initalization. Because the library never calls malloc(), memory used stays 100% predictable.</p>
<ul>
<li><strong>FIFO (First-In First-Out)</strong><br>
Circular Buffer uses First-In and First Put principle. Meaning the element oldest elentb written to the buffer is always the first one read and removed. It used two core principle - Push &amp; Pop - to manage the data flow.</li>
</ul>
<p><strong>Push (Writing Pointer)</strong>:</p>
<pre><code>bool  push(CircularBuffer  *cb, uint8_t  v);
</code></pre>
<p>Accepts Circular Buffer(cb) Struct memory address and an unsigned integer of 1 byte as arguments. If the buffer is not full then the Write Pointer (cb-&gt;end) writes the uint8_t v into it’s current address and increment the Write Pointer to the next slot. (wrapping back to cb-&gt;buffer if it reaches cb-&gt;buffer_end)</p>
<ul>
<li><strong>Why used Static Memory</strong></li>
</ul>
<p><code>bool pop(CircularBuffer *cb, uint8_t *v);</code></p>
<p>Accepts Circular Buffer(cb) memory address and an unsigned integer of 1 byte as arguments (both Called by reference). If buffer is not empty, then the Read Pointer (cb-&gt;start)  reads the element stored in the block and store the bytes into *val:</p>
<pre><code>*val  =  *cb-&gt;start;
</code></pre>
<p>Then we increment the cb-&gt;start to read point the next unread memory address. (wrapping back to cb-&gt;buffer, If it reaches cb-&gt;buffer_end.). Passing val as a pointer let’s pop() return a bool status (true/false) while simultaneously outputting the reterived byte.</p>
<h2 id="project-structure">Project Structure</h2>
<p>Project is written with clean code with This project is organized with a clean separation of concerns, keeping interface declarations, core implementation, and test cases in dedicated directories.</p>
<p><img src="assests/folder_structure.svg" alt="Project Folder Structure"></p>
<p><strong>Folder Structure</strong><br>
Folder structure is divided into 3 parts.</p>
<ol>
<li><strong>./Includes</strong><br>
/cir_buffer.h : Contains the Circular Buffer struct definition and public function declarations.</li>
<li><strong>./Src</strong><br>
/cir_buffer.c: Contains the definitions of all function declared in the header file using raw pointer arithmetics.</li>
<li><strong>./Testing</strong><br>
/testing_cir_buffer.c : Test the overall project, including verifying that popped values remains in the physical RAM until overwritten by function push() - even though the buffer treats those slots as free.</li>
</ol>
<pre class=" language-c"><code class="prism  language-c"><span class="token keyword">typedef</span>  <span class="token keyword">struct</span> <span class="token punctuation">{</span>
<span class="token comment">// uint8_t = unsigned integer having 1 byte</span>
uint8_t  <span class="token operator">*</span>buffer<span class="token punctuation">;</span>
uint8_t  <span class="token operator">*</span>buffer_end<span class="token punctuation">;</span>
uint8_t  <span class="token operator">*</span>start<span class="token punctuation">;</span> <span class="token comment">// Reading pointer</span>
uint8_t  <span class="token operator">*</span>end<span class="token punctuation">;</span> <span class="token comment">// Writing pointer</span>
<span class="token punctuation">}</span> CircularBuffer<span class="token punctuation">;</span>

<span class="token operator">/</span><span class="token comment">/**Function Prototypes  
// Initialize the circular buffer
bool  cir_buffer_init(CircularBuffer  *cb, uint8_t  *array, size_t  size);

// Some helper function
bool  isFull(const  CircularBuffer  *cb);
bool  isEmpty(const  CircularBuffer  *cb);

// First In, First Out operations
bool  push(CircularBuffer  *cb, uint8_t  v);
bool  pop(CircularBuffer  *cb, uint8_t  *v);

// Some helper function
bool  getSingleElement(CircularBuffer  *cb, uint8_t  *val, int  i);
</span></code></pre>

