<map version="1.0.1">
<!-- To view this file, download free mind mapping software FreeMind from http://freemind.sourceforge.net -->
<node CREATED="1741224599782" ID="ID_799396767" MODIFIED="1741224616468" TEXT="Force Tracking Impedance Control of Robot Manipulators Under Unknown Environment">
<node CREATED="1741224755210" ID="ID_1736436403" MODIFIED="1741224760298" POSITION="right" TEXT="Abstract"/>
<node CREATED="1741224772677" ID="ID_1381811486" MODIFIED="1741224946026" POSITION="left" TEXT="Introduction">
<icon BUILTIN="full-1"/>
<node CREATED="1741226336028" FOLDED="true" ID="ID_64546036" MODIFIED="1741337343623">
<richcontent TYPE="NODE"><html>
  <head>
    
  </head>
  <body>
    <p>
      First, the authors talk about force control, <b>applications</b>, <b>demand</b>&#160; of using force control is increasing.&#160;
    </p>
    <p>
      Next, the authors introduce impedance control.
    </p>
    <p>
      <b>Problem 1</b>: Unknown robot dynamic uncertainty. (position tracking error is big).
    </p>
    <p>
      <b>Problem 2</b>: The force tracking capability (
    </p>
    The ability to follow (track) the desired force trajectory over time, even when <b>the environment&#8217;s stiffness or position is unknown</b>

    <p>
      ).
    </p>
    <p>
      <b>Problem 3</b>:The controller must be robust (deal with unknown environment).<br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
    </p>
    <p>
      <b>Several work</b>&#160;(Solutions): (<b>GIC,NN,Fuzzy-NN,Adaptive, integral control, force based on linear mode</b>l).
    </p>
    <p>
      Finally: They proposed the new method.
    </p>
    <ul>
      <li>
        The main idea is minimize the force error by using apdaptive law.
      </li>
      <li>
        Stability and convergence.<br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
      </li>
      <li>
        Simulation results confirm in 3DOF.<br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
      </li>
      <li>
        Experimental in PUMA 560 robot.<br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
      </li>
    </ul>
    <p>
      
    </p>
    <p>
      <br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
      
    </p>
    <p>
      <br align="-webkit-auto" style="font-variant: normal; letter-spacing: normal; line-height: normal; text-indent: 0px; text-transform: none; white-space: normal; word-spacing: 0px" />
      
    </p>
  </body>
</html></richcontent>
<node CREATED="1741226843564" ID="ID_1340812368" MODIFIED="1741226890323" TEXT="Force control based on linear model [8,9]"/>
<node CREATED="1741226890816" ID="ID_876355010" MODIFIED="1741226983628" TEXT="integral control combined with robust position control [10]"/>
<node CREATED="1741226984064" ID="ID_1996247103" MODIFIED="1741226998035" TEXT="Generalized impendance control"/>
<node CREATED="1741227010776" ID="ID_789158864" MODIFIED="1741227070172" TEXT="Adaptive control to estimate environment stiffness or adjust the controller gains[12,14]"/>
<node CREATED="1741227111208" ID="ID_1033087810" MODIFIED="1741227124723" TEXT="neural network"/>
<node CREATED="1741227125169" ID="ID_1232649714" MODIFIED="1741227164196" TEXT="Fuzzy neuro for unknown objects [20,21]"/>
<node CREATED="1741227165344" ID="ID_1334467134" MODIFIED="1741227207307" TEXT="Adaptive for minimize force error [22]"/>
</node>
<node CREATED="1741226432784" ID="ID_116438715" MODIFIED="1741226432784" TEXT=""/>
</node>
<node CREATED="1741224966599" ID="ID_1042723987" MODIFIED="1741224978516" POSITION="left" TEXT="Conclusion">
<icon BUILTIN="full-9"/>
</node>
<node CREATED="1741224783921" ID="ID_1315658684" MODIFIED="1741224948884" POSITION="right" TEXT="Impedance force control">
<icon BUILTIN="full-2"/>
<node CREATED="1741227515214" ID="ID_1940217338" MODIFIED="1741227565098" TEXT="the robotic dynamics in joint space-&gt;  in Cartesian space"/>
<node CREATED="1741227580977" ID="ID_627499289" MODIFIED="1741227645652" TEXT="The basic impedance control concept"/>
</node>
<node CREATED="1741224800678" ID="ID_8109666" MODIFIED="1741224951018" POSITION="right" TEXT="Force tracking impedance control Scheme">
<icon BUILTIN="full-3"/>
<node CREATED="1741227708120" ID="ID_664040895" MODIFIED="1741227773577">
<richcontent TYPE="NODE"><html>
  <head>
    
  </head>
  <body>
    <p>
      propose a two-phase control algorithm:
    </p>
  </body>
</html></richcontent>
<node CREATED="1741227775896" ID="ID_1947190464" MODIFIED="1741227826837">
<richcontent TYPE="NODE"><html>
  <head>
    
  </head>
  <body>
    <p>
      Free-space control (the robot is approaching <b>toward</b>&#160;the environment)
    </p>
  </body>
</html></richcontent>
<font NAME="SansSerif" SIZE="12"/>
</node>
<node CREATED="1741227783624" ID="ID_866970753" MODIFIED="1741227841133" TEXT="Contact -space control(the end-effector is in contact with the environment)"/>
</node>
</node>
<node CREATED="1741224822790" ID="ID_205465625" MODIFIED="1741224952902" POSITION="right" TEXT="Adaptive impedance force control">
<icon BUILTIN="full-4"/>
<node CREATED="1741228625193" ID="ID_309267378" MODIFIED="1741228662733" TEXT="Introduce adaptive law adjusted online according to the force error"/>
</node>
<node CREATED="1741224843991" ID="ID_313191114" MODIFIED="1741224955664" POSITION="right" TEXT="Stability and convergence of adaptive control law">
<icon BUILTIN="full-5"/>
<node CREATED="1741228722027" ID="ID_424672269" MODIFIED="1741228770396" TEXT="Taylor series expansion."/>
<node CREATED="1741228778968" ID="ID_1913998908" MODIFIED="1741228780981" TEXT="Laplace transform."/>
</node>
<node CREATED="1741224872214" ID="ID_161787580" MODIFIED="1741228836890" POSITION="right" TEXT="Robust position control algorithm">
<arrowlink DESTINATION="ID_161787580" ENDARROW="Default" ENDINCLINATION="0;0;" ID="Arrow_ID_516157622" STARTARROW="None" STARTINCLINATION="0;0;"/>
<linktarget COLOR="#b0b0b0" DESTINATION="ID_161787580" ENDARROW="Default" ENDINCLINATION="0;0;" ID="Arrow_ID_516157622" SOURCE="ID_161787580" STARTARROW="None" STARTINCLINATION="0;0;"/>
<icon BUILTIN="full-6"/>
<node CREATED="1741228840210" ID="ID_737920194" MODIFIED="1741228848629" TEXT="Like TDE"/>
</node>
<node CREATED="1741224906408" ID="ID_429892130" MODIFIED="1741224960418" POSITION="right" TEXT="Simulation studies">
<icon BUILTIN="full-7"/>
</node>
<node CREATED="1741224925742" ID="ID_1044247789" MODIFIED="1741224963923" POSITION="right" TEXT="Experimental studies">
<icon BUILTIN="full-8"/>
</node>
</node>
</map>
