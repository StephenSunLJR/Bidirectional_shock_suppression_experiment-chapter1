
(cl:in-package :asdf)

(defsystem "grinding_experiment-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils :geometry_msgs-msg
               :std_msgs-msg
)
  :components ((:file "_package")
    (:file "GrindingDiagnostics" :depends-on ("_package_GrindingDiagnostics"))
    (:file "_package_GrindingDiagnostics" :depends-on ("_package"))
    (:file "GrindingPlot" :depends-on ("_package_GrindingPlot"))
    (:file "_package_GrindingPlot" :depends-on ("_package"))
    (:file "GrindingTarget" :depends-on ("_package_GrindingTarget"))
    (:file "_package_GrindingTarget" :depends-on ("_package"))
  ))